//
// Created by bkg2k on 01/06/25.
//
#pragma once

#include <utils/String.h>
#include <utils/os/fs/Path.h>
#include "IThemeContextualVariableResolver.h"
#include "ThemeContexts.h"

// Forward declaration
class FileData;
class SystemData;

class ThemeContextualizedComponent
{
  public:
    //! Constructor
    explicit ThemeContextualizedComponent(IThemeContextualVariableResolver& resolver)
      : mResolver(resolver)
      , mLastSystem(nullptr)
      , mLastGame(nullptr)
      , mSensitivity(ThemeContexts::None)
    {}
    //! Default destructor
    ~ThemeContextualizedComponent() = default;

    /*!
     * @brief Set
     * @param system
     * @param game
     */
    void SetContext(SystemData* system, FileData* game)
    {
      bool refresh = (system != mLastSystem && hasFlag(mSensitivity, ThemeContexts::DisplayedSystem)) ||
                     (game != mLastGame && hasFlag(mSensitivity, ThemeContexts::GameAndSystem)) ||
                     (hasFlag(mSensitivity, ThemeContexts::Global));
      if (refresh)
      {
        mLastSystem = system;
        mLastGame = game;
        OnThemeContextChanged();
      }
    }

    //! Check if the compopnent has any context sensibility
    [[nodiscard]] bool HasContextualVariables() const { return mSensitivity != ThemeContexts::None; }

  protected:
    /*!
     * @brief Analyze the given string, looking for contextual variables and store
     * the result as "contextual state"
     * @param string String in which to look for contextual variables
     */
    void AnalyzeContext(const String& string) { mSensitivity = mResolver.AnalyseContextualVariables(string); }

    /*!
     * @brief Analyze the given string, looking for contextual variables and store
     * the result as "contextual state"
     * @param string String in which to look for contextual variables
     */
    void AnalyzeContext(const Path& string) { AnalyzeContext(string.ToString()); }

    /*!
     * @brief Resolve variables in the given text
     * @param textToTransform text in which to resolve variables
     */

    void ResolveContextVariables(String& textToTransform) { mResolver.ResolveContextualVariables(mSensitivity, textToTransform, mLastSystem, mLastGame); }

    /*!
     * @brief Implementation must react to context change and refresh its contextual property
     */
    virtual void OnThemeContextChanged() = 0;

  private:
    //! Variable reolver
    IThemeContextualVariableResolver& mResolver;
    SystemData* mLastSystem;
    FileData* mLastGame;
    ThemeContexts mSensitivity;
};