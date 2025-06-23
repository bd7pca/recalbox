//
// Created by bkg2k on 02/06/25.
//
#pragma once

#include "TextComponent.h"
#include <themes/ThemeContextualizedComponent.h>
#include <themes/ThemeManager.h>

class ExtraTextComponent : public TextComponent
                         , private ThemeContextualizedComponent
{
  public:
    explicit ExtraTextComponent(IThemeContextualVariableResolver& resolver, WindowManager& window)
      : TextComponent(window)
      , ThemeContextualizedComponent(resolver)
    {
      SetThemeContextLink(this);
    }

    /*
     * TextComponent
     */

    //! Called when a new text is set
    void TextIsAboutToChange(const String& text) final { AnalyzeContext(text); }

    //! Transform text using variable resolver
    void TransformText(String& text) final { ResolveContextVariables(text); };

    /*
     * ThemeContextualizedComponent implementation
     */

    /*!
     * @brief Implementation must react to context change and refresh its contextual property
     */
    void OnThemeContextChanged() final { TextComponent::ForceTextUpdate(); }
};
