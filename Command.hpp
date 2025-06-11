#ifndef COMMAND_HPP
#define COMMAND_HPP

// #include "Game.hpp"
#include "Player.hpp"
#include <memory>
#include <string>
#include <vector>
class Game;
class Player;

class Command // abstract
{
public:
  virtual ~Command() = default;
  virtual bool execute(Game &game, Player &player) = 0;

  explicit Command(const std::vector<std::string> &params)
    : params_(params)
  {
  }

protected:
  std::vector<std::string> params_;
};

using Command_ptr = std::unique_ptr<Command>;

#endif // !COMMAND_HPP
