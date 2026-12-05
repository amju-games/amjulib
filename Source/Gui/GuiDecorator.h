// * AMJULIB *
// (c) Copyright Juliet Colman 2000-2026
#pragma once

#include "GuiComposite.h"

namespace Amju
{
// * GuiDecorator *
// Composite with one child. Subclasses change colour, position, etc of the child element.
class GuiDecorator : public GuiComposite
{
public:
  bool Load(File* f) override;
  bool Save(File* f) override;

  void SetHasFocus(bool f) override;
  bool HasFocus() const override;

  GuiElement* GetChild();
  const GuiElement* GetChild() const;
};
}

