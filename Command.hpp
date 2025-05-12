#ifndef COMMAND_HPP
#define COMMAND_HPP

// #include "Game.hpp"
#include "Player.hpp"
#include <memory>
#include <string>
#include <vector>
class Game;
class Player;

class Command
{
  virtual ~Command() = default;

  virtual bool execute(Game &game, Player &player, const std::vector<std::string> &params) = 0;
};

using Command_ptr = std::unique_ptr<Command>;

#endif // !COMMAND_HPP
