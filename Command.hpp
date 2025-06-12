#ifndef COMMAND_HPP
#define COMMAND_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// header of the Command class. its the base class all other commands inherit from
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#include "Player.hpp"
#include <memory>
#include <string>
#include <vector>
class Game;
class Player;

/// @brief abstract Base class for all the Commands
class Command // abstract
{
public:
  virtual ~Command() = default;

  /// @brief pure virtual class for inheritance
  /// @param game the current game
  /// @param player the Player executing the command
  /// @return true, if the round should end
  virtual bool execute(Game &game, Player &player) = 0;

  /// @brief constructor for the command class
  /// @param params the user input params
  explicit Command(const std::vector<std::string> &params)
    : params_(params)
  {
  }

protected:
  std::vector<std::string> params_; /// the parameters for the command
};

using Command_ptr = std::unique_ptr<Command>;

#endif // !COMMAND_HPP
