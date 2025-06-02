//
// Created by bkg2k on 02/06/25.
//
#pragma once

#include "VideoComponent.h"
#include <themes/ThemeContextualizedComponent.h>
#include <themes/ThemeManager.h>

class ExtraVideoComponent : public VideoComponent
                          , private ThemeContextualizedComponent
{
  public:
    explicit ExtraVideoComponent(IThemeContextualVariableResolver& resolver, WindowManager& window, IVideoComponentAction* actionInterface)
      : VideoComponent(window, actionInterface)
      , ThemeContextualizedComponent(resolver)
    {}

    /*
     * TextComponent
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
    void OnThemeContextChanged() final { VideoComponent::OnPathChanged(); }
};
