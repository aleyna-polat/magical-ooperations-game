#ifndef CREATURE_COMMAND_HPP
#define CREATURE_COMMAND_HPP

#include "Command.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

/// @brief helper class for the Creature command
class CreatureCommand : public Command
{
public:
  /// @brief constuctor for the CreatureCommand class
  /// @params user input params
  CreatureCommand(const std::vector<std::string> &params);

  /// @brief executes the Creature command, which places a chosen creature into the chosen slot in the field zone
  /// @params game the current game
  /// @player the player issuing the command
  /// @return false since the round should not end
  bool execute(Game &game, Player &player);
};

#endif // !CREATURE_COMMAND_HPP
