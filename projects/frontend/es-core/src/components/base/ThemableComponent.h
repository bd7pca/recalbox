//
// Created by bkg2k on 14/12/23.
//
#pragma once

#include <components/base/Component.h>
#include <components/base/Themable.h>
#include "themes/ThemeContextualizedComponent.h"

class ThemableComponent : public Component
                        , public Themable
{
  public:
    explicit ThemableComponent(WindowManager& manager)
      : Component(manager)
      , Themable(this)
      , mContextLink(nullptr)
    {
    }

    //! Link setter
    void SetThemeContextLink(ThemeContextualizedComponent* link) { mContextLink = link; }

    //! Link getter
    [[nodiscard]] ThemeContextualizedComponent* ThemeContextLink() const { return mContextLink; }

  private:
    ThemeContextualizedComponent* mContextLink;
};
