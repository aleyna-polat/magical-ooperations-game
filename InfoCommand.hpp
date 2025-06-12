#ifndef INFO_COMMAND_HPP
#define INFO_COMMAND_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// this header file is here to define the InfoCommand class.
// this class executes the Info command, which gives info over a specific card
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

/// @brief helper class for the Info Command
class InfoCommand : public Command
{
public:
  /// @brief constructor for the InfoCommand class
  /// @param params <CARD_ID> should only contain the card id of the card you want to know more of
  InfoCommand(const std::vector<std::string> &params);

  /// @brief executes the Info Command which prints the info of a selected card
  /// @param game the current game
  /// @param player unused
  /// @return false, since the round should not end
  bool execute(Game &game, Player &player);
};

#endif // !INFO_COMMAND_HPP
