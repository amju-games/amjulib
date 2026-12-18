// * AMJULIB *
// (c) Copyright Juliet Colman 2000-2026

#include "precomp.h" // first include

#include <AmjuFirst.h>
#include "GuiButton.h"
#include "GuiCheck.h"
#include "GuiComposite.h"
#include "GuiDecAnimation.h"
#include "GuiDecAnimRandom.h"
#include "GuiDecChoose.h"
#include "GuiDecColour.h"
#include "GuiDecColourPalette.h"
#include "GuiDecHide.h"
#include "GuiDecInclude.h"
#include "GuiDecRotate.h"
#include "GuiDecScale.h"
#include "GuiDecShader.h"
#include "GuiDecTranslate.h"
#include "GuiDialog.h"
#include "GuiElastic.h"
#include "GuiFactory.h"
#include "GuiFileDialog.h"
#include "GuiFileListBox.h"
#include "GuiImage.h"
#include "GuiKeyboard.h"
#include "GuiListBox.h"
#include "GuiMenu.h"
#include "GuiObjView.h"
#include "GuiPoly.h"
#include "GuiRect.h"
#include "GuiScroll.h"
#include "GuiSlider.h"
#include "GuiSpline.h"
#include "GuiSprite.h"
#include "GuiText.h"
#include "GuiText2.h"
#include "GuiTextEdit.h"
#include "GuiWindow.h"
#include <AmjuFinal.h>

namespace Amju
{
template <class T>
GuiElement* CreateT() { return new T; }

GuiFactory::GuiFactory()
{
  Add(GuiButton::NAME, &CreateT<GuiButton>);
  Add(GuiCheck::NAME, &CreateT<GuiCheck>);
  Add(GuiComposite::NAME, &CreateT<GuiComposite>);
  Add(GuiDecAnimation::NAME, &CreateT<GuiDecAnimation>);
  Add(GuiDecAnimRandom::NAME, &CreateT<GuiDecAnimRandom>);
  Add(GuiDecChoose::NAME, &CreateT<GuiDecChoose>);
  Add(GuiDecColour::NAME, &CreateT<GuiDecColour>);
  Add(GuiDecColourPalette::NAME, &CreateT<GuiDecColourPalette>);
  Add(GuiDecHide::NAME, &CreateT<GuiDecHide>);
  Add(GuiDecInclude::NAME, &CreateT<GuiDecInclude>);
  Add(GuiDecRotate::NAME, &CreateT<GuiDecRotate>);
  Add(GuiDecScale::NAME, &CreateT<GuiDecScale>);
  Add(GuiDecShader::NAME, &CreateT<GuiDecShader>);
  Add(GuiDecTranslate::NAME, &CreateT<GuiDecTranslate>);
  Add(GuiDialog::NAME, &CreateT<GuiDialog>);
  Add(GuiElastic::NAME, &CreateT<GuiElastic>);
  Add(GuiFileDialog::NAME, &CreateFileDialog);
  Add(GuiFileListBox::NAME, &CreateFileListBox);
  Add(GuiFlush::NAME, &CreateT<GuiFlush>);
  Add(GuiImage::NAME, &CreateT<GuiImage>);
  Add(GuiKeyboard::NAME, &CreateT<GuiKeyboard>);
  Add(GuiListBox::NAME, &CreateListBox);
  Add(GuiMenu::NAME, &CreateT<GuiMenu>);
  Add(GuiObjView::NAME, &CreateObjView);
  Add(GuiPoly::NAME, &CreateT<GuiPoly>);
  Add(GuiRect::NAME, &CreateT<GuiRect>);
  Add(GuiScroll::NAME, &CreateT<GuiScroll>);
  Add(GuiSlider::NAME, &CreateT<GuiSlider>);
  Add(GuiSprite::NAME, &CreateT<GuiSprite>);
  Add(GuiSpline::NAME, &CreateT<GuiSpline>);
  Add(GuiText::NAME, &CreateT<GuiText>);
  Add(GuiText2::NAME, &CreateT<GuiText2>);
  Add(GuiTextEdit::NAME, &CreateT<GuiTextEdit>);
  Add(GuiWindow::NAME, &CreateT<GuiWindow>);
}
}
