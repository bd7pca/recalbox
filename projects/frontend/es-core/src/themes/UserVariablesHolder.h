//
// Created by bkg2k on 27/06/25.
//
#pragma once

#include "UserVariable.h"
#include "utils/storage/HashMap.h"

// forward declaration
class FileData;

class UserVariablesHolder
{
  public:
    /*!
     * @brief Constructor
     * @param resolver Contextual variable reolver
     */
    explicit UserVariablesHolder(IThemeContextualVariableResolver& resolver, const SystemData* system)
      : mSystem(system)
      , mResolver(resolver)
    {}

    //! Clear all variables
    void Clear() { mVariables.clear(); }

    /*!
     * @brief Add a new variable
     * @param name Variable name
     * @param value Variable value
     */
    void Add(const String& name, const String& value);

    /*!
     * @brief Resolve everything possible, i.e. all user variabless, global variables and displayed system variables
     * game variables and displayed system with offset are not resolved
     */
    void ResolveUserVariables();

    /*!
     * @brief Resolve everything than can be resolved in the given string
     * @param value Value in which to resolve variable
     * @paral game optional game for context resolution
     */
    void Resolve(String& value, FileData* game) { mResolver.ResolveContextualVariables(ThemeContexts::All, value, mSystem, game); }

    /*!
     * @brief Resolve everything than can be resolved in the given string. This method is used mostly
     * in ThemeData while reading theme
     * @param value Value in which to resolve variable
     * @return Resolved string
     */
    String Resolve(const char* value) { String s(value); Resolve(s, nullptr); return s; }

  private:
    //! System reference (may be null)
    const SystemData* mSystem;
    //! Contextual variable Resolver
    IThemeContextualVariableResolver& mResolver;
    //! Variable storage
    HashMap<String, UserVariable> mVariables;

    /*!
     * @brief Validate variabla name
     * @param name Name to validate
     * @return True if the name is valid, false otherwise
     */
    static bool ValidateName(const String& name);
};
