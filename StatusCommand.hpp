#ifndef STATUS_COMMAND_HPP
#define STATUS_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

/// @brief helper class for the Status command
class StatusCommand : public Command
{
public:
  /// @brief constructor for the StatusCommand class 
  /// @param params the user input parameters
  explicit StatusCommand(const std::vector<std::string> &params);

  /// @brief executes the Status command which prints the status of the chosen player
  /// @param game the current game
  /// @param player the player issuing the command
  /// @return false, since the round should not end
  bool execute(Game &game, Player &player) override;
};

#endif // !STATUS_COMMAND_HPP
