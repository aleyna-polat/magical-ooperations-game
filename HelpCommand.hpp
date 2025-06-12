#ifndef HELP_COMMAND_HPP
#define HELP_COMMAND_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// this header is for the HelpCommand class.
// it executes the Help command, which prints a helpful message for the player explaining what they can do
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

/// @brief helper class for the Help command
class HelpCommand : public Command
{
public:
  /// @brief constructor for the HelpCommand class
  /// @param params should be empty
  explicit HelpCommand(const std::vector<std::string> &params);

  /// @brief excectues the Help command, which prints a helpful message for the player
  /// @param game the current game
  /// @param player unused
  /// @return false, since the round should not end
  bool execute(Game &game, Player &player) override;
};

#endif // !HELP_COMMAND_HPP
