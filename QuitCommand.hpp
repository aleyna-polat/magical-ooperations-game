#ifndef QUIT_COMMAND_HPP
#define QUIT_COMMAND_HPP

#include "Command.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

/// @brief helper class for the Quit command
class QuitCommand : public Command
{
public:
  /// @brief constructor for the QuitCommand class
  /// @param params the user input parametere
  explicit QuitCommand(const std::vector<std::string> &params);

  /// @brief executes the Quit command which quits the game and ends the round
  /// @param game the current game 
  /// @param player the Player issuing the command
  /// @return false, if the params are false, true otherwise  
  bool execute(Game &game, Player &player) override;
};
#endif // !QUIT_COMMAND_HPP
