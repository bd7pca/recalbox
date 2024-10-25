//
// Created by bkg2k on 21/10/24.
//
#pragma once

#include <guis/menus/MenuDefinition.h>
#include "guis/menus/base/Menu.h"
#include "utils/eval/SimpleExpressionEvaluator.h"

// Forward declaration
class WindowManager;
class MenuProvider;
class MenuProcessor;

class MenuBuilder : public Menu
                  , public SimpleExpressionEvaluator::IIdentifierEvaluator
{
  public:
    /*!
     * @brief Constructor
     * @param definition Menu definition
     * @param menuProcessor Menu event processor
     */
    MenuBuilder(WindowManager& window, MenuProvider& provider, MenuProcessor& processor, const MenuDefinition& definition, IGlobalVariableResolver& resolver)
      : Menu(window, definition.mCaption, String::Empty, definition.mAnimated)
      , mProvider(provider)
      , mProcessor(processor)
      , mResolver(resolver)
      , mDefinition(definition)
    {}

    //! Destructor
    ~MenuBuilder();

    /*!
     * @brief Inherited classes must add items in here
     */
    void BuildMenuItems() final;

  private:
    //! Provider
    MenuProvider& mProvider;
    //! Provider
    MenuProcessor& mProcessor;
    //! Global resolver
    IGlobalVariableResolver& mResolver;
    //!< Definition
    const MenuDefinition& mDefinition;

    //! Menu items
    HashMap<ItemBase*, const ItemDefinition*> mItemsLinks;

    /*
     * Reboot/Relaunch management
     */

    /*!
     * @brief Called when the user delays the reboot action
     * @param window Window manager instance
     */
    static void RebootPending(WindowManager* window);

    /*
     * Item creation
     */

    //! Add given item according to its type
    void AddItem(const ItemDefinition& item);

    //! Text item helper
    void AddText(const ItemDefinition& item, const String& text);
    //! Bar item helper
    void AddBar(const ItemDefinition& item, const String& text, float ratio, bool grayed);
    //! Action item helper
    void AddAction(const ItemDefinition& item, const String& action, bool positive, bool grayed);
    //! List item helper
    template<class T> void AddList(const ItemDefinition& item, const SelectorEntry<T>::List& values, const T& value, const T& defaultValue, bool grayed);

    /*
     * SimpleExpressionEvaluator::IIdentifierEvaluator
     */

    /*!
     * @brief Must return a boolean evaluation of the given identifier
     * @param identifier String identifier to evaluate
     * @return True or false depending of the identifier evaluation
     */
    bool EvaluateIdentifier(const String& identifier) final;
};


