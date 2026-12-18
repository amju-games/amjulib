// * AMJULIB *
// (c) Copyright Juliet Colman 2000-2026

#include "precomp.h" // first include
#include "GuiDecHide.h"

namespace Amju
{
bool GuiDecHide::Save(File* f)
{
  if (!f->Write(GetTypeName()))
  {
    return false;
  }
  return GetChild()->Save(f);
}

bool GuiDecHide::Load(File* f)
{
  if (!GuiDecorator::Load(f))
  {
    return false;
  }

  SetName("hide-" + GetChild()->GetName());

  // Intially, descendants are hidden, unless SetVisible called on
  //  this, or we get animated to .5 or greater.
  SetVisible(false);

  return true;
}

void GuiDecHide::Animate(float animValue)
{
  SetVisible(animValue >= .5f);
}
}

