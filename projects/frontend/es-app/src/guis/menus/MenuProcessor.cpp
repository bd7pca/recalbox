//
// Created by bkg2k on 17/10/24.
//

#include "MenuProcessor.h"
#include "MenuItemType.h"
#include "MenuProvider.h"

void MenuProcessor::SubMenuSelected(int id)
{
  mMenuProvider.ShowMenu(id, *mSystem, *mGame);
}

bool MenuProcessor::IsMenuUnselectable(const String& identifier)
{
  return false;
}
