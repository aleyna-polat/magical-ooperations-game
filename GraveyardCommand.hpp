#ifndef GRAVEYARD_COMMAND_HPP
#define GRAVEYARD_COMMAND_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// this header file is for the GraveyardCommand class.
// this class executes the Graveyard command, which prints the graveyard of the current player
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

/// @brief helper class for the Graveyard command
class GraveyardCommand : public Command
{
public:
  /// @brief constructor for the GraveyardCommand class
  /// @param params should be empty
  GraveyardCommand(const std::vector<std::string> &params);

  /// @brief executes the Graveyard command which prints the current Players graveyard
  /// @param game the current game
  /// @param Player the Player issuing the command
  /// @return false
  bool execute(Game &game, Player &Player) override;
};

#endif // !GRAVEYARD_COMMAND_HPP
