#include "BattleCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
BattleCommand::BattleCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool BattleCommand::execute(Game &game, Player &player)
{
  (void)game;
  (void)player;
  return true;
}
