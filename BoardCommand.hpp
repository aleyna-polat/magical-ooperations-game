#ifndef BOARD_COMMAND_HPP
#define BOARD_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

/// @brief helper class for the Board command
class BoardCommand : public Command
{
public:
  /// @brief constructor for the BoardCommand class
  /// @param params params from the user input
  explicit BoardCommand(const std::vector<std::string> &params);

  /// @brief executes the Board command. which toggles if the board should be printed
  /// @param game the current Game oject
  /// @param player reference to the current Player executing the command
  /// @return true, if the round should end
  bool execute(Game &game, Player &player) override;
};

#endif // !BOARD_COMMAND_HPP
