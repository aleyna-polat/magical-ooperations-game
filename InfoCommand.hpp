#ifndef INFO_COMMAND_HPP
#define INFO_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class InfoCommand : public Command
{
public:
  InfoCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &player);
};

#endif // !INFO_COMMAND_HPP
