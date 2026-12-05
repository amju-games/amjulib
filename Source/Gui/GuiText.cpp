// * AMJULIB *
// (c) Copyright Juliet Colman 2000-2026

#include "precomp.h" // first include

#include <AmjuFirst.h>
#include <algorithm>
#include <AmjuGL.h>
#include <Colour.h>
#include "DrawBorder.h"
#include "DrawRect.h"
#include "Font.h"
#include "GuiText.h"
#include <StringUtils.h>
#include <Timer.h>
#include <TextToSpeech.h>
#include <TriList.h>
#include <AmjuFinal.h>

//#define TEXT_RECT_DEBUG

namespace Amju
{
bool GuiTextBase::Load(File* f)
{
  if (!GuiElement::Load(f))
  {
    return false;
  }
  return LoadTextInfo(f);
}

const char* GuiText::NAME = "gui-text";

GuiText::GuiText()
{
  m_fontName = "arial";
  m_fontPathFilename = "font2d/arial-font.font";
  m_just = AMJU_JUST_CENTRE;
  m_inverse = false;
  m_drawBg = false;
  m_textSize = 1.0f;
  static const Colour WHITE(1, 1, 1, 1);
  static const Colour BLACK(0, 0, 0, 1);
  m_bgCol = WHITE;
  m_fgCol = BLACK;
  SetCharTime(0);
  m_isMulti = false;
  m_topLine = 0;
  m_first = 0;
  m_last = 0;
  m_caret = 0;
  m_selectedText = 0;
}

void GuiText::SetScaleX(float scaleX)
{
  m_scaleX = scaleX;
}

float GuiText::GetScaleX() const
{
  return m_scaleX;
}

void GuiText::TextToSpeech()
{
#ifdef AMJU_TEXT_TO_SPEECH
  if (!m_text.empty())
  {
    Amju::TextToSpeech(m_text);
  }
#endif
}

float GuiTextBase::CalcLineHeight() const
{
  // m_spacingY: scales gaps between lines.
  // Font has the same kind of attribute, so we can specify once for
  //  the font, then override for individual text.
  return CHAR_HEIGHT_FOR_SIZE_1 * m_textSize *
    m_spacingY *
    m_font->GetYSpacing();
}

Vec2f GuiTextBase::CalcSizeToText() const
{
  float lineH = CalcLineHeight();
  if (IsMulti())
  {
    float longest = 0;
    for (unsigned int i = 0; i < m_lines.size(); i++)
    {
      float w = GetTextWidth(m_lines[i]);
      longest = std::max(longest, w);
    }

    Vec2f size(
      longest,
      (float)(m_lines.size()) * lineH);

    return size;
  }
  else
  {
    Vec2f size(GetTextWidth(m_text), lineH);
    return size;
  }
}

void GuiTextBase::SizeToText()
{
  SetSize(CalcSizeToText());
}

void GuiText::SetCharTime(float secs)
{
  m_charTime = secs;
  m_currentCharTime = 0;
  m_currentChar = 0;
}

void GuiText::SetFontSize(float textSize)
{
  m_textSize = textSize;
  RecalcFirstLast();
}

float GuiText::GetFontSize() const
{
  return m_textSize;
}

void GuiText::SetJust(Just j)
{
  m_just = j;
  RecalcFirstLast();
}

void GuiText::SetInverse(bool inv)
{
  m_inverse = inv;
}

void GuiText::SetDrawBg(bool drawBg)
{
  m_drawBg = drawBg;
}

void GuiTextBase::SetFgCol(const Colour& col)
{
  m_fgCol = col;
}

void GuiTextBase::SetBgCol(const Colour& col)
{
  m_bgCol = col;
}

Font* GuiTextBase::GetFont()
{
  if (!m_font)
  {
    m_font = (Font*)TheResourceManager::Instance()->GetRes(m_fontPathFilename);
  }

  Assert(m_font);
  return m_font;
}

void GuiTextBase::SetFont(Font* font)
{
  m_font = font;
}

void GuiTextBase::SetFont(const std::string& fontName)
{
  m_fontPathFilename = fontName;
  GetFont();
}

void GuiText::Draw()
{
  if (!IsVisible())
  {
    return;
  }

  // TODO make this a flag ?
#ifdef TEXT_RECT_DEBUG
  DrawBorder(this, Colour(1, 1, 1, 1)); 
#endif // _DEBUG

  bool inverse = (m_inverse || IsSelected());

  if (m_drawBg)
  {
    DrawFilled(this, inverse ? m_fgCol : m_bgCol);
  }

  ReallyDraw();

  /*
  // Drop shadow version:
  // Only works if no BG. TODO Drop shadow dir, colours
  PushColour();
  ReallyDraw();
  AmjuGL::PushMatrix();
  AmjuGL::Translate(0, 0.01f, 0);
  AmjuGL::SetColour(0, 0, 0, 1);
  ReallyDraw();
  AmjuGL::PopMatrix();
  PopColour();
  */
}

void GuiText::ReallyDraw()
{
  Font* font = GetFont();

  bool inverse = (m_inverse || IsSelected());

  float oldSize = font->GetSize();
  font->SetSize(m_textSize * oldSize);

  if (m_isMulti)
  {
    DrawMultiLine(inverse ? m_bgCol : m_fgCol, inverse ? m_fgCol : m_bgCol);
  }
  else
  {
    DrawSingleLine(false, m_first, m_last, inverse ? m_bgCol : m_fgCol, inverse ? m_fgCol : m_bgCol);

    // Draw selected - do draw BG
    if (m_caret != m_selectedText)
    {
      int left = std::min(m_caret, m_selectedText);
      int right = std::max(m_caret, m_selectedText);
    
      DrawSingleLine(true, left, right, inverse ? m_fgCol : m_bgCol, inverse ? m_bgCol : m_fgCol);
    }
  }

  font->SetSize(oldSize);
}

float GuiText::CalcYToCentreVerticallyMultiLine()
{
  const Vec2f& pos = GetCombinedPos();
  const int lines = static_cast<int>(m_lines.size());
  float y = pos.y - CalcLineHeight();
  float yoff = GetSize().y - lines * CalcLineHeight();
  y -= yoff * 0.5f;
  return y;
}

void GuiText::DrawMultiLine(const Colour& fg, const Colour& bg)
{
  int lines = static_cast<int>(m_lines.size());
  
  bool rebuild = false;
  if (m_triLists.empty())
  {
    rebuild = true;
  }
  
  Font* font = GetFont();
  font->BindTexture();
  
  Vec2f pos = GetCombinedPos();

  float y = CalcYToCentreVerticallyMultiLine();

  // The extra fudge factor here is so we don't discard the last line
  //  when it fits ok, because it's a borderline case.
  float minY = pos.y - GetSize().y - 0.01f;

  PushColour();
  MultColour(fg);
  for (auto i = 0; i < lines; i++)
  {
    std::string str = m_lines[i];

    float x = GetCombinedPos().x;
    if (m_just == AMJU_JUST_RIGHT)
    {
      x += GetSize().x - GetTextWidth(str) / m_textSize;
    }
    else if (m_just == AMJU_JUST_CENTRE)
    {
      float tw = GetTextWidth(str) / m_textSize;
      float sx = GetSize().x;
      x += (sx - tw) * 0.5f;
    }

    if (rebuild)
    {
      TriList* triList = Amju::MakeTriList(font->MakeTriList(0, 0, str.c_str(), m_scaleX));
      m_triLists.push_back(triList);
      Assert((int)m_triLists.size() == i + 1);
    }
    
    Assert((int)m_triLists.size() > i);
    AmjuGL::PushMatrix();
    AmjuGL::Translate(x, y, 0);
    AmjuGL::Draw(m_triLists[i]);
    AmjuGL::PopMatrix();

    y -= CalcLineHeight();
    // TODO Make text a window so lines will be clipped
    if (y < minY)
    {
      break;
    }
  }
  PopColour();
}

void GuiText::RecalcFirstLast()
{
  int first = m_first;
  int last = m_last;

  GetFirstLast(0, &m_first, &m_last);

  if (first != m_first || last != m_last)
  {
    m_triList = 0; // force rebuild
    m_triLists.clear();
  }
}

float GuiText::CalcYToCentreVerticallySingleLine()
{
  const Vec2f& pos = GetCombinedPos();
  return pos.y - GetSize().y * 0.5f - CalcLineHeight() * 0.5f;
}

void GuiText::DrawSingleLine(
  bool selected, int first, int last, const Colour& fg, const Colour& bg)
{
  // NB This is single line only, need another path for multi-line.
  // Decide on character range to draw
  std::string str = m_text.substr(first, last - first);
  //Trim(&str); ?

  // Centre the text vertically
  float y = CalcYToCentreVerticallySingleLine();

  float x = 0; // text x pos
  float xmin = 0; // bounding rect min and max x
  float xmax = 0;
  float startX = GetCombinedPos().x;

  Vec2f size = GetSize();
  switch (m_just)
  {
  case AMJU_JUST_LEFT:
    xmin = (GetFont()->GetTextWidth(m_text.substr(m_first, first - m_first))) + startX;
    xmax = (GetFont()->GetTextWidth(m_text.substr(m_first, last - m_first))) + startX;
    x = xmin;
    break;

  case AMJU_JUST_RIGHT:
    x = GetCombinedPos().x + size.x - GetTextWidth(str);
    break;
      
  case AMJU_JUST_CENTRE:
    // divide by font size required to fix centering, but TODO: why??
    float w = GetTextWidth(str) / GetFontSize();
    x = GetCombinedPos().x + 0.5f * (size.x - w);
    xmin = x;
    xmax = x + w * GetFontSize();
    break;
  }

  if (m_charTime > 0)
  {
    // Gradually reveal text
    if (m_currentChar <= last)
    {
      str = str.substr(0, m_currentChar);

      m_currentCharTime += TheTimer::Instance()->GetDt();
      if (m_currentCharTime >= m_charTime)
      {
        m_currentChar++;
        m_currentCharTime = 0;
        m_triList = 0; // force rebuild
      }
    }
  }

  PushColour();
  MultColour(fg);
  
  Font* font = GetFont();
  if (selected && !m_triListSelection)
  {
    m_triListSelection = Amju::MakeTriList(font->MakeTriList(0, 0, str.c_str(), m_scaleX));
  }
  else if (!selected && !m_triList)
  {
    m_triList = Amju::MakeTriList(font->MakeTriList(0, 0, str.c_str(), m_scaleX));
  }
  
  font->BindTexture();
  AmjuGL::PushMatrix();
  AmjuGL::Translate(x, y, 0);
  AmjuGL::Draw(selected ? m_triListSelection : m_triList);
  AmjuGL::PopMatrix();

  PopColour();
}

void GuiText::PrintLine(const std::string& str, float x, float y)
{
  Font* font = GetFont();
  if (!m_triList)
  {
    m_triList = Amju::MakeTriList(font->MakeTriList(0, 0, str.c_str(), m_scaleX));
  }
  
  font->BindTexture();
  AmjuGL::PushMatrix();
  AmjuGL::Translate(x, y, 0);
  AmjuGL::Draw(m_triList);
  AmjuGL::PopMatrix();
}

void GuiText::GetFirstLast(int line, int* first, int* last)
{
  *first = 0;
  *last = static_cast<int>(m_text.size());
  Vec2f size = GetSize();

  switch (m_just)
  {
  case AMJU_JUST_LEFT:
    while (GetFont()->GetTextWidth(m_text.substr(0, *last)) > size.x)
    {
      (*last)--;
    }
    return;

  case AMJU_JUST_RIGHT:
    while (GetFont()->GetTextWidth(m_text.substr(*first)) > size.x)
    {
      (*first)++;
    }
    return;

  case AMJU_JUST_CENTRE:
    while (GetFont()->GetTextWidth(m_text.substr(*first, *last - *first)) > size.x)
    {
      (*first)++;
      (*last)--;
    }
    return;

  default:
    Assert(0);
  }
}

std::string GuiTextBase::ReplaceEscaped(const std::string& escapedText)
{
  // Replace special codes for italics etc
  const char* ITALICS_ON = "\x01"; // match codes in Font
  const char* ITALICS_OFF = "\x02";

  std::string text;
  text = Replace(escapedText, "<i>", ITALICS_ON);
  text = Replace(text, "</i>", ITALICS_OFF);

  // Replace the string "\n" with newline character
  text = Replace(text, "\\n", "\n");

  // Convert escape sequences
  text = ReplaceUtf8EscapedChars(text);

  return text;
}

void GuiText::SetText(const std::string& escapedText)
{
  auto text = ReplaceEscaped(escapedText);

  if (text == m_text)
  {
    return;
  }

  m_text = text;

  m_triList = 0; // force rebuild
  m_triLists.clear();

  if (m_isMulti)
  {
    float availWidth = GetSize().x;
    m_lines = WordWrap(m_text, availWidth, WidthFinder(this));
  }

  m_currentChar = 0;
  m_currentCharTime = 0;

  RecalcFirstLast();
}

bool GuiTextBase::IsMulti() const
{
  return m_isMulti;
}

int GuiTextBase::GetNumLines() const
{
  if (IsMulti())
  {
    return static_cast<int>(m_lines.size());
  }
  return 1; 
}

void GuiTextBase::SetIsMulti(bool multi)
{
  if (multi == m_isMulti) return;
  m_isMulti = multi;
  SetText(m_text);
}

void GuiText::SetIsMulti(bool multi)
{
  if (multi == m_isMulti) return;

  m_isMulti = multi;
  SetText(m_text);
  RecalcFirstLast();
}

float GuiTextBase::GetTextWidth(const std::string& text) const
{
  float textWidth = const_cast<GuiTextBase*>(this)->GetFont()->GetTextWidth(text);
  return textWidth * m_scaleX * m_textSize;
}

static std::string JustificationString(GuiText::Just j, GuiText::VJust vj)
{
  std::string s;

  // Add string for horizontal justification
  static const std::map<GuiText::Just, std::string> JUST_MAP = 
  {
    {GuiText::AMJU_JUST_LEFT, "left"},
    {GuiText::AMJU_JUST_RIGHT, "right"},
    {GuiText::AMJU_JUST_CENTRE, "centre"}
  };
  s += ", " + JUST_MAP.at(j);

  // Add string for vertical justification
  static const std::map<GuiText::VJust, std::string> VJUST_MAP =
  {
    {GuiText::AMJU_VJUST_TOP, "top"},
    {GuiText::AMJU_VJUST_BOTTOM, "bottom"},
    {GuiText::AMJU_VJUST_CENTRE, "vcentre"}
  };
  s += ", " + VJUST_MAP.at(vj);

  return s;
}

bool GuiTextBase::Save(File* f)
{
  if (!f->Write(GetTypeName()))
  {
    return false;
  }
  if (!GuiElement::Save(f))
  {
    return false;
  }
  if (!SaveTextInfo(f))
  {
    return false;
  }
  return true;
}

bool GuiText::SaveTextInfo(File* f)
{
  if (!f->WriteComment("// \"" + m_text + "\""))
  {
    return false;
  }
  if (!f->Write(m_preLocalisedText))
  {
    return false;
  }
  // TODO
  std::string s = m_fontName + ", " + std::to_string(m_textSize);
  if (m_inverse)
  {
    s += ", inv";
  }
  if (m_isMulti)
  {
    s += ", multi";
  }

  s += ", fgcol=" + ToHexString(m_fgCol);
  s += ", bgcol=" + ToHexString(m_bgCol);
  s += ", sx=" + ToString(m_scaleX);
  s += ", spY=" + ToString(m_spacingY);
  
  s += JustificationString(m_just, m_vjust);

  if (!f->Write(s))
  {
    return false;
  }

  return true;
}

bool GuiTextBase::ParseFontInfoLine(File* f)
{
  std::string s;
  // TODO Flags for multiline/word wrap
  // font name, font size, etc
  // Get font name and size
  if (!f->GetDataLine(&s))
  {
    f->ReportError("Expected font info");
    return false;
  }

  Strings strs = Split(s, ',');
  int size = static_cast<int>(strs.size());
  if (size < 2)
  {
    f->ReportError("Unexpected font info: " + s);
  }
  Assert(size >= 2);

  m_fontName = strs[0];
  std::string fontPathFilename = "font2d/" + m_fontName + "-font.font";
  m_font = (Font*)TheResourceManager::Instance()->GetRes(fontPathFilename);
  if (!m_font)
  {
    f->ReportError("Failed to load font " + fontPathFilename);
    return false;
  }
  m_textSize = ToFloat(strs[1]);

  // Optional flags and attributes 
  for (auto i = 2; i < size; i++)
  {
    std::string s = strs[i];
    Trim(&s);
    // Each attrib can be a single token or a pair of strings split by '='
    auto attrib = Split(s, '=');

    bool ok = (attrib.size() == 1 && HandleAttrib(attrib[0])) ||
      (attrib.size() == 2 && HandleAttrib(attrib[0], attrib[1]));

    if (!ok)
    {
      f->ReportError("Unexpected GUI text attrib: " + s);
      return false;
    }
  }
  return true;
}

bool GuiText::LoadTextInfo(File* f)
{
  std::string text;
  if (!f->GetLocalisedString(&text, &m_preLocalisedText))
  {
    f->ReportError("GUI Text: Expected localised string");
    return false;
  }
  
  // Special code for empty string is $$$empty -- see File::GetDataLine() 
  //  - because an actual empty string will be ignored

  if (!ParseFontInfoLine(f))
  {
    return false;
  }

  SetText(text);

  RecalcFirstLast();
  return true;
}

bool GuiTextBase::HandleAttrib(const std::string& s)
{
  if (s == "left")
  {
    m_just = AMJU_JUST_LEFT;
    return true;
  }
  else if (s == "right")
  {
    m_just = AMJU_JUST_RIGHT;
    return true;
  }
  else if (s == "centre") 
  {
    m_just = AMJU_JUST_CENTRE;
    return true;
  }
  else if (s == "top")
  {
    m_vjust = AMJU_VJUST_TOP;
    return true;
  }
  else if (s == "bottom")
  {
    m_vjust = AMJU_VJUST_BOTTOM;
    return true;
  }
  else if (s == "vcentre")
  {
    m_vjust = AMJU_VJUST_CENTRE;
    return true;
  }
  else if (s == "multi")
  {
    SetIsMulti(true);
    return true;
  }
  return false;
}

bool GuiTextBase::HandleAttrib(
  const std::string& key, const std::string& value)
{
  if (key == "bgcol")
  {
    auto optionalColour = FromHexString(value);
    if (optionalColour)
    {
      m_bgCol = *optionalColour;
      return true;
    }
    else
    {
      return false;
    }
  }
  else if (key == "fgcol")
  {
    auto optionalColour = FromHexString(value);
    if (optionalColour)
    {
      m_fgCol = *optionalColour;
      return true;
    }
    else
    {
      return false;
    }
  }
  else if (key == "sx")
  {
    m_scaleX = ToFloat(value);
    return true;
  }
  else if (key == "spY")
  {
    m_spacingY = ToFloat(value);
    return true;
  }

  return false;
}

bool GuiText::HandleAttrib(const std::string& s)
{
  if (GuiTextBase::HandleAttrib(s)) return true;

  if (s == "inv")
  {
    m_inverse = true;
    return true;
  }
  return false;
}

bool GuiText::HandleAttrib(const std::string& key, const std::string& value)
{
  // Special case handling of "bgcol"
  if (key == "bgcol")
  {
    auto optionalColour = FromHexString(value);
    if (optionalColour)
    {
      m_bgCol = *optionalColour;
      m_drawBg = true;
      return true;
    }
    else
    {
      return false;
    }
  }
  else if (key == "reveal")
  {
    // Arg is seconds to reveal each character in text
    const float t = ToFloat(value);
    SetCharTime(t);
    return true;
  }
  // After the type-specific block because of special case handling of "bgcol".
  if (GuiTextBase::HandleAttrib(key, value))
  {
    return true;
  }
  return false;
}

const Colour& GuiTextBase::GetFgCol() const
{
  return m_fgCol;
}

const Colour& GuiTextBase::GetBgCol() const
{
  return m_bgCol;
}

Texture* GuiText::GetTexture()
{
  return nullptr; // TODO
}
}

