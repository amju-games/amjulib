// * AMJULIB *
// (c) Copyright Juliet Colman 2000-2026

#include "precomp.h" // first include

#include <AmjuFirst.h>
#include <AmjuGL.h>
#include <DrawRect.h>
#include <Timer.h>
#include <TextToSpeech.h>
#include "CursorManager.h"
#include "GuiButton.h"
#include "Font.h"
#include "Screen.h"
#include "EventPoller.h"
#include "SoundManager.h"
#include "StringUtils.h"
#include <AmjuFinal.h>

#define ENABLE_FOCUS_BUTTON

//#define BUTTON_DEBUG

namespace Amju
{
GuiButton::GuiButton()
{
  m_image = new GuiImage;
  m_guiText = new GuiText;
}

bool GuiButtonBase::HasFocus() const 
{
  return IsFocusButton();
}

void GuiButton::AdjustTextPos()
{
  // TODO This would be much simpler if GuiButtonBase was a Composite.
  // Then we could also have layers of images, text, etc.
  // Make sure text is positioned properly, may have been moved in code since Load
  Vec2f pos = GetLocalPos();
  Vec2f size = GetSize();
  pos.x -= size.x * 0.25f;
  m_guiText->SetLocalPos(pos);
}

void GuiButton::AdjustTextSize()
{
  // Button text tends to get truncated, so extend the size of the text
//  (TODO This might be a bug in RecalcFirstLast when font size != 1)
  Vec2f size = GetSize();
  size.x *= 1.5f;
  m_guiText->SetSize(size);
}

std::string GuiButtonBase::s_clickFilename;

// Focus and Cancel buttons
static GuiButtonBase* focusButton = nullptr;
static GuiButtonBase* cancelButton = nullptr;

GuiButtonBase::GuiButtonBase()
{
  m_isMouseOver = false;
  m_isPressed = false;
  m_isEnabled = true;
  m_showIfFocus = true;
  m_onPressedDown = 0;
}

GuiButtonBase::~GuiButtonBase()
{
  // Done in Listener dtor:
  // TheEventPoller::Instance()->RemoveListener(this); 

  if (this == focusButton) focusButton = nullptr;
  if (this == cancelButton) cancelButton = nullptr;
}

void GuiButtonBase::SetTexture(Texture* tex) 
{ 
  m_image->SetTexture(tex); 
}

Texture* GuiButtonBase::GetTexture()
{
  return m_image->GetTexture();
}

bool GuiButtonBase::IsEnabled() const
{
  if (!m_onPressedDown && !m_pCommand && !m_commandFunc)
  {
    return false;
  }

  // Get the combined colour for this button - disable if less than 50% alpha
  if (m_combinedColour.m_a < 0.5f)
  {
    return false;
  }
  
  return m_isEnabled;
}

void GuiButtonBase::SetIsEnabled(bool b)
{
  m_isEnabled = b;
}

bool GuiButtonBase::IsCancelButton() const
{
  return (cancelButton == this);
}

void GuiButtonBase::SetIsCancelButton(bool isCancelButton)
{
#ifdef ENABLE_FOCUS_BUTTON

  if (isCancelButton)
  {
    cancelButton = this;
  }
  else
  {
    cancelButton = 0;
  }

#endif // ENABLE_FOCUS_BUTTON
}

bool GuiButtonBase::IsFocusButton() const
{
  return (focusButton == this);
}

void GuiButtonBase::SetIsFocusButton(bool isFocusButton)
{
#ifdef ENABLE_FOCUS_BUTTON

  if (isFocusButton)
  {
    focusButton = this;
  }
  else
  {
    focusButton = nullptr;
  }

#endif //ENABLE_FOCUS_BUTTON
}

void GuiButtonBase::SetShowIfFocus(bool s)
{
  m_showIfFocus = s;
}

void GuiButtonBase::OnGetFocus()
{
  SetIsFocusButton(true);
}

void GuiButtonBase::TextToSpeech()
{
#ifdef AMJU_TEXT_TO_SPEECH
  if (!m_guiText.GetText().empty())
  {
    Amju::TextToSpeech(m_guiText.GetText());
  }
#endif
}

void GuiButtonBase::SetOnPressedDownFunc(CommandFunc f)
{
  m_onPressedDown = f;
}

void GuiButtonBase::OnPressedDown()
{
  if (m_onPressedDown)
  {
    m_onPressedDown(this);
  }
}

void GuiButtonBase::ClickSound() const
{ 
  if (!s_clickFilename.empty())
  {
    SoundManager* s = TheSoundManager::Instance();
    s->PlayWav(s_clickFilename);
  }
}

void GuiButtonBase::SetClickFilename(const std::string& clickFilename)
{
  s_clickFilename = clickFilename;
}

bool GuiButtonBase::Save(File* f)
{
  if (!GuiElement::Save(f))
  {
    return false;
  }
  if (!m_image->SaveImageInfo(f))
  {
    return false;
  }
  if (!m_guiText->SaveTextInfo(f))
  {
    return false;
  }
  return true;
}

bool GuiButtonBase::Load(File* f)
{
  if (!GuiElement::Load(f))
  {
    return false;
  }

  // Set image size from overall size, as we don't load image size.
  m_image->SetSize(GetSize());
  if (!m_image->LoadImageInfo(f))
  {
    return false;
  }
  // Save stretched image size back into overall size
  SetSize(m_image->GetSize());

  // Button textures don't wrap
  // (Probably not worth worrying about)
  GetTexture()->SetWrapMode(AmjuGL::AMJU_TEXTURE_CLAMP);

  AdjustTextPos();
  AdjustTextSize();
  //Vec2f pos = GetLocalPos();
  //Vec2f size = GetSize();
  //pos.x -= size.x * 0.25f;
  //m_guiText->SetLocalPos(pos);
  //size.x *= 1.5f;
  //m_guiText->SetSize(size);

  // Load text
  if (!m_guiText->LoadTextInfo(f))
  {
    return false;
  }

  m_guiText->SetParent(GetParent()); // s/b this, no??
//?  m_image->SetParent(this); //GetParent());

  // Use text BG colour to tint the button image, but don't draw a text background, which is a
  //  solid rectangle.
  SetButtonColour(m_guiText->GetBgCol());
  // Doesn't exist in GuiTextBase... deprecated and false anyway tho, right?
  //m_guiText->SetDrawBg(false);

  // Set up focus image, using standard image as a template.
  InitFocusImage();

  SetFocusColour(m_guiText->GetBgCol());

#if defined(WIN32) || defined(MACOSX)
  // Check for initial mouse over
  Rect rect = GetRect(this); 
  if (TheCursorManager::Instance()->IsCursorIn(rect))
  {
    SetIsMouseOver(true);
  }
#endif

#ifdef _DEBUG
  // For debugging, set names of member elements
  m_guiText->SetName("text for button " + m_name + ": \"" + m_guiText->GetText() + "\"");
  m_image->SetName("image for button " + m_name);
#endif
    
  return true;
}

void GuiButtonBase::DrawFocus()
{
  if ((IsFocusButton() || IsCancelButton()) && m_showIfFocus)
  {
    // Draw flashing focus border
    static float t = 0; // TODO I guess this is ok if only one button can have focus
    PushColour();
    if (IsFocusButton())
    {
      const float dt = TheTimer::Instance()->GetDt();
      t += dt;
      const float s = (sin(t * 5.0f) + 1.0f) * 0.5f;
      const Colour fg = m_guiText->GetFgCol();
      const Colour c = Interpolate(m_focusColour, fg, s);
      MultColour(c);
    }
    else
    {
      MultColour(Colour(1, 0, 0, 1));
    }

    SetFocusImagePosSize();
    m_focusImage->Draw();

    PopColour();
  }
}

void GuiButtonBase::SetFocusImagePosSize()
{
  // Set up focus image size and position.
  // For an image: increase size, and move so that larger image
  //  is centred on the button image.
  // This would work for a sprite cell too, but for a patch, we 
  //  would want to set the corner sizes.

  Rect r = GetRect(m_image);
  const float BORDER = 0.05f; // TODO make this configurable
  const float bh = BORDER;
  // Use aspect ratio to get a uniform-looking size increase
  const float bw = BORDER * static_cast<float>(Screen::Y()) / static_cast<float>(Screen::X());
  const float xmin = r.GetMin(0) - bw;
  const float xmax = r.GetMax(0) + bw;
  const float ymin = r.GetMin(1) - bh;
  const float ymax = r.GetMax(1) + bh;
  r.Set(xmin, xmax, ymin, ymax);

  m_focusImage->SetLocalPos(Vec2f(xmin, ymax));
  m_focusImage->SetSize(Vec2f(xmax - xmin, ymax - ymin));
}

void GuiButtonBase::InitFocusImage()
{
  m_focusImage = m_image->Clone();

  m_focusImage->SetParent(nullptr);

#ifdef _DEBUG
  // For debugging, set name
  m_focusImage->SetName("focus image for button " + m_name);
#endif
}

void GuiButtonBase::Draw()
{
  if (!IsVisible())
  {
    return;
  }

  AmjuGL::PushMatrix();
  if (m_isPressed)
  {
    const float PRESSED_OFFSET = 0.01f;
    AmjuGL::Translate(PRESSED_OFFSET, -PRESSED_OFFSET, 0);
  }

  if (IsMouseOver())
  {
    // TODO This is no good, the size change depends on the position of the button.
    // Scale + Translate is required.
    const float SCALE = 1.01f;
    AmjuGL::Scale(SCALE, SCALE, 1.0f);
  }

  DrawFocus(); // flashing border

  PushColour();
  MultColour(m_buttonColour);

  // TODO This might not work for GuiSprites
  m_image->SetLocalPos(GetCombinedPos());

  // TODO Does this work with GuiSprite?
  m_image->Draw();
  
  // Get the combined colour for this button - so we can disable in IsEnabled
  m_combinedColour = AmjuGL::GetColour();
  
  PopColour();

  AdjustTextPos(); //??? just do this once in load, no?

  m_guiText->Draw();

#ifdef DRAW_BOUNDING_RECT
  // Draw bounding rect
  AmjuGL::SetIdentity();
  Rect r = GetRect(this);
  PushColour();
  AmjuGL::SetColour(Colour(0, 0, 0, 1));
  AmjuGL::Disable(AmjuGL::AMJU_TEXTURE_2D);
  DrawRect(r);
  AmjuGL::Enable(AmjuGL::AMJU_TEXTURE_2D);
  PopColour();
#endif // DRAW_BOUNDING_RECT

  AmjuGL::PopMatrix();
}

bool GuiButtonBase::OnCursorEvent(const CursorEvent& ce)
{
  if (!IsVisible() ||!IsEnabled())
  {
    return false;
  }

  // Point in button rectangle ?
  Rect r = GetRect(this);
  SetIsMouseOver(r.IsPointIn(Vec2f(ce.x, ce.y)));
    
  // This isn't right - only handled if we click the button
  ////  return m_isMouseOver; // handled if over this button 

  return false;
}

bool GuiButtonBase::OnKeyEvent(const KeyEvent& ke)
{
  if (!IsVisible() ||!IsEnabled())
  {
    return false;
  }

  if ((IsFocusButton()  && ke.keyType == AMJU_KEY_ENTER)  ||
      (IsCancelButton() && ke.keyType == AMJU_KEY_ESC))
  {
    m_isPressed = ke.keyDown;
    if (ke.keyDown)
    {
      ClickSound();
    }
    else
    {
      ExecuteCommand();
    }
    return true; // handled
  }
  return false;
}

bool GuiButtonBase::OnMouseButtonEvent(const MouseButtonEvent& mbe)
{
  if (!IsVisible() ||!IsEnabled())
  {
    return false;
  }
 
  // If event is mouse button up, and button is pressed, and mouse is over button,
  // then trigger command.
  if (mbe.button == AMJU_BUTTON_MOUSE_LEFT)
  {
    if (mbe.isDown)
    {
      // Point in button rectangle ?
      Rect r = GetRect(this);
      SetIsMouseOver(r.IsPointIn(Vec2f(mbe.x, mbe.y)));
    
      m_isPressed = IsMouseOver();
      if (m_isPressed)
      {
        ClickSound();
        // Don't make button the focus when clicked - this would remove the focus from
        //  any edit box which we want to receive keyboard events.
        //SetHasFocus(true);
        OnPressedDown();
        return true; // handled
      }
    }
    else
    {
#ifdef AMJU_IOS
        if (IsMouseOver())
#else
      if (IsMouseOver() && m_isPressed) // Only execute if we are on button when we release
#endif
      {
        // Execute command for this button
        //ClickSound();
        ExecuteCommand();
        //m_isMouseOver = false; // once clicked, revert to unselected.. OK?? No, is very annoying
        m_isPressed = false; // mouse is released whether command executed or not
#ifdef BUTTON_DEBUG
        std::cout << "Button up for " << m_name << " - executed command\n";
#endif
        return true; // handled
      }
      m_isPressed = false; // mouse is released whether command executed or not
    }
  }
  return false; // not handled
}

bool GuiButtonBase::OnButtonEvent(const ButtonEvent& be)
{
  if (!IsVisible() ||!IsEnabled())
  {
    return false;
  }

  // TODO Configurable buttons, so static var/manager
  if (be.button == AMJU_BUTTON_A)
  {
    MouseButtonEvent mbe;
    mbe.isDown = be.isDown;
    mbe.button = AMJU_BUTTON_MOUSE_LEFT;
    OnMouseButtonEvent(mbe);

/*
    if (be.isDown)
    {
      ClickSound();
      m_isPressed = HasFocus(); 
      return m_isPressed;
    }
    else if (HasFocus())
    {
      // Execute command for this button
      ExecuteCommand();
      m_isPressed = false;
      return true; // handled
    }
*/
  }
  return false; // not handled
}

void GuiButtonBase::SetText(const std::string& text)
{
  m_guiText->SetText(text);
}

void GuiButtonBase::SetTextColour(const Colour& col)
{
  m_guiText->SetFgCol(col);
}

void GuiButtonBase::SetButtonColour(const Colour& col)
{
  m_buttonColour = col;
}

bool GuiButtonBase::IsMouseOver() const
{
  return m_isMouseOver;
}

void GuiButtonBase::SetIsMouseOver(bool m)
{
  if (m && !m_isMouseOver)
  {
    // Could vibrate, or TTS the text
  }

  m_isMouseOver = m;

  /* Terrible idea
  if (m)
  {
    SetIsFocusButton(true);
  }
  */
}

bool GuiButtonBase::IsPressed() const
{
  return m_isPressed;
}

const Colour& GuiButtonBase::GetTextColour() const
{
  return m_guiText->GetFgCol();
}

const Colour& GuiButtonBase::GetButtonColour() const
{
  return m_buttonColour;
}

void GuiButtonBase::SetFocusColour(const Colour& col)
{
  m_focusColour = col;
}

const Colour& GuiButtonBase::GetFocusColour() const
{
  return m_focusColour;
}

WeakPtr<GuiTextBase> GuiButtonBase::GetGuiText()
{
  return m_guiText;
}
}
