#ifndef BATTLE_COMMAND_HPP
#define BATTLE_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class BattleCommand : public Command
{
public:
  BattleCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &player);
};

#endif // !BATTLE_COMMAND_HPP
