#ifndef BATTLE_COMMAND_HPP
#define BATTLE_COMMAND_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// header of the Battle command class. The command places a chosen creature from the field into the corresponding battle
// field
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

/// @brief helper class for the Battle command
class BattleCommand : public Command
{
public:
  /// @brief constructor for the BattleCommand class
  /// @param params <FIELD_SLOT> <BATTLE_SLOT>, chosen field slot and battle slot. other than that, empty
  BattleCommand(const std::vector<std::string> &params);

  /// @brief executes the Battle command. which places a creature from the field into the battle slot
  /// @param game the current Game class
  /// @param player reference to the Player executing the command
  /// @return true if the round should end
  bool execute(Game &game, Player &player);
};

#endif // !BATTLE_COMMAND_HPP
