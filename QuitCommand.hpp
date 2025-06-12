#ifndef QUIT_COMMAND_HPP
#define QUIT_COMMAND_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// in this file the QuitCommand class is defined.
// it executes the Quit command, which closes the program.
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#include "Command.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

/// @brief helper class for the Quit command
class QuitCommand : public Command
{
public:
  /// @brief constructor for the QuitCommand class
  /// @param params should be empty
  explicit QuitCommand(const std::vector<std::string> &params);

  /// @brief executes the Quit command which quits the game and ends the round
  /// @param game the current game
  /// @param player unused
  /// @return false, if the params are false, true otherwise
  bool execute(Game &game, Player &player) override;
};
#endif // !QUIT_COMMAND_HPP
