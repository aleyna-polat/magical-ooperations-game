#ifndef INFO_COMMAND_HPP
#define INFO_COMMAND_HPP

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
  /// @param params the user input parameters
  InfoCommand(const std::vector<std::string> &params);

  /// @brief executes the Info Command which prints the info of a selected card
  /// @param game the current game
  /// @param player the palyer issuing the command
  /// @return false, since the round should not end
  bool execute(Game &game, Player &player);
};

#endif // !INFO_COMMAND_HPP
