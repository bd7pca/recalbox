//
// Created by bkg2k on 02/06/25.
//
#pragma once

#include "TextScrollComponent.h"
#include <themes/ThemeContextualizedComponent.h>
#include <themes/ThemeManager.h>

class ExtraTextScrollComponent : public TextScrollComponent
                               , private ThemeContextualizedComponent
{
  public:
    explicit ExtraTextScrollComponent(IThemeContextualVariableResolver& resolver, WindowManager& window)
      : TextScrollComponent(window)
      , ThemeContextualizedComponent(resolver)
    {
      SetThemeContextLink(this);
    }

    /*
     * TextScrollComponent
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
    void OnThemeContextChanged() final { TextScrollComponent::ForceTextUpdate(); }
};
