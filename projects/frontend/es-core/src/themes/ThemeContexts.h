//
// Created by bkg2k on 01/06/25.
//
#pragma once

#include <utils/cplusplus/Bitflags.h>

/*!
 * @brief Store the context sensitivity after analysis.
 * The component may react to global context or system/game contexts
 * Also displayed system may be different from real system
 */
enum class ThemeContexts
{
  None            = 0, //!< Not reactive to anything: does not contains any variable
  Global          = 1, //!< Global context, must refresh everytime
  DisplayedSystem = 2, //!< Displayed system (real + virtual)
  GameAndSystem   = 4, //!< Game context and its real system
};

DEFINE_BITFLAG_ENUM(ThemeContexts, int);