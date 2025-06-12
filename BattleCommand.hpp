#ifndef BATTLE_COMMAND_HPP
#define BATTLE_COMMAND_HPP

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
  /// @param params params from the user input
  BattleCommand(const std::vector<std::string> &params);

  /// @brief executes the Battle command. which places a creature from the field into the battle slot
  /// @param game the current Game class
  /// @param player reference to the Player executing the command
  /// @return true if the round should end
  bool execute(Game &game, Player &player);
};

#endif // !BATTLE_COMMAND_HPP
