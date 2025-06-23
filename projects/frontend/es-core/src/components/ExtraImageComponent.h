//
// Created by bkg2k on 02/06/25.
//
#pragma once

#include "ImageComponent.h"
#include <themes/ThemeContextualizedComponent.h>
#include <themes/ThemeManager.h>

class ExtraImageComponent : public ImageComponent
                          , private ThemeContextualizedComponent
{
  public:
    explicit ExtraImageComponent(IThemeContextualVariableResolver& resolver, WindowManager& window)
      : ImageComponent(window)
      , ThemeContextualizedComponent(resolver)
    {
      SetThemeContextLink(this);
    }

    /*
     * ImageComponent
     */

    //! Called when a new path is set
    void PathIsAboutToChange(const Path& path) final { AnalyzeContext(path); }

    //! Transform text using variable resolver
    void TransformPath(Path& path) final { ResolveContextVariables((String&)path); };

    /*
     * ThemeContextualizedComponent implementation
     */

    /*!
     * @brief Implementation must react to context change and refresh its contextual property
     */
    void OnThemeContextChanged() final { ImageComponent::OnPathChanged(); }
};
