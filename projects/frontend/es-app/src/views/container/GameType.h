//
// Created by bkg2k on 12/06/25.
//
#pragma once

//! Game type
enum class GameType
{
  Normal, //!< Is a normal game/folder
  // Non-Arcade Parent/Child relation
  ParentGameClosed,
  ParentGameOpen,
  ChildGame,
  // Arcade Parent/Clone relation
  ArcadeParent,
  ArcadeClone,
  ArcadeOrphan,
  ArcadeIllegal,
};
