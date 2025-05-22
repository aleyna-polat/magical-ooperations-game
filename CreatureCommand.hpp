#ifndef CREATURE_COMMAND_HPP
#define CREATURE_COMMAND_HPP

#include "Command.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class CreatureCommand : public Command
{
public:
  CreatureCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &Player);
};

#endif // !CREATURE_COMMAND_HPP
