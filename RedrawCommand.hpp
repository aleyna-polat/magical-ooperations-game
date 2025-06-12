#ifndef REDRAW_COMMAND_HPP
#define REDRAW_COMMAND_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// in this file the RedrawCommand class is defined.
// it executes the Redraw command, which lets the player draw another hand if they are not happy with the one they got.
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

/// @brief helper class for the Redraw command
class RedrawCommand : public Command
{
public:
  /// @brief constructor for the RedrawCommand class
  /// @param params should be empty
  RedrawCommand(const std::vector<std::string> &params);

  /// @brief executes the Redraw command, which puts the players hand cards at the bottom of the deck and draws one less
  /// again
  /// @param game the current game
  /// @param player the Player issuing the command
  /// @return false, since the round should not end
  bool execute(Game &game, Player &player);
};

#endif // !REDRAW_COMMAND_HPP
