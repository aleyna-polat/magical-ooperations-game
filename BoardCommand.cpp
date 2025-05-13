#include "BoardCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
BoardCommand::BoardCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool BoardCommand::execute(Game &game, Player &player)
{
  (void)player;
  if (!params_.empty())
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }

  game.togglePrintBoard();
  return false;
}
