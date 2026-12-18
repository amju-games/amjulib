// * AMJULIB *
// (c) Copyright Juliet Colman 2000-2026
#pragma once

#include "GuiDecorator.h"

namespace Amju
{
// * GuiDecHide *
// Decorator which hides child. 
// Intially, descendants are hidden, unless SetVisible called on
//  this, or we get animated to .5 or greater.
class GuiDecHide : public GuiDecorator
{
public:
  static constexpr const char* NAME = "hide";
  std::string GetTypeName() const override { return NAME; }

  GuiDecHide* Clone() override { return new GuiDecHide(*this); }

  bool Load(File*) override;
  bool Save(File*) override;

  void Animate(float animValue) override;
};
}

