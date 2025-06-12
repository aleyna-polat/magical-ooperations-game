#ifndef DONE_COMMAND_HPP
#define DONE_COMMAND_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// this header file is for the DoneCommand class.
// this class executes the Done command, which quits the game.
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

/// @brief helper class for the Done command
class DoneCommand : public Command
{
public:
  /// @brief constructor for the DoneCommand class
  /// @param params should be empty
  explicit DoneCommand(const std::vector<std::string> &params);

  /// @brief executes the Done Command, which tells the game that the user wants the round to end
  /// @param game the current game
  /// @param player the Player executing the command
  /// @return true, if the parametes are correct
  bool execute(Game &game, Player &player) override;
};

#endif // !DONE_COMMAND_HPP
