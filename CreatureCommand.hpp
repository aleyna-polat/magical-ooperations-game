#ifndef CREATURE_COMMAND_HPP
#define CREATURE_COMMAND_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// this header file is for the Creature Command class. this command plays a creature out of the players hand unto the
// field they choose
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#include "Command.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

/// @brief helper class for the Creature command
class CreatureCommand : public Command
{
public:
  /// @brief constuctor for the CreatureCommand class
  /// @param params <HAND_CARD_ID> <FIELD_SLOT>, chosen hand card id and field slot, other than that empty
  CreatureCommand(const std::vector<std::string> &params);

  /// @brief executes the Creature command, which places a chosen creature into the chosen slot in the field zone
  /// @param game the current game
  /// @param player the player issuing the command
  /// @return false since the round should not end
  bool execute(Game &game, Player &player);
};

#endif // !CREATURE_COMMAND_HPP
