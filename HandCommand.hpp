#ifndef HAND_COMMAND_HPP
#define HAND_COMMAND_HPP

#include "Command.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

/// @brief helper class that executes the Hand command
class HandCommand : public Command
{
public:
  /// @brief constructor for thee HandCommand
  /// @param params the user input parameters
  explicit HandCommand(const std::vector<std::string> &params);

  /// @brief executes the Hand command, which prints the hand cards of the current player
  /// @param game the current game
  /// @param player the Player issuing the command
  /// @return false since the round should not end
  bool execute(Game &game, Player &player) override;
};

#endif // !HAND_COMMAND_HPP
