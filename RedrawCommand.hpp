#ifndef REDRAW_COMMAND_HPP
#define REDRAW_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class RedrawCommand : public Command
{
public:
  RedrawCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &player);
};

#endif // !REDRAW_COMMAND_HPP
