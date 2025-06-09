#include "DoneCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
DoneCommand::DoneCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool DoneCommand::execute(Game &game, Player &player)
{
  if (!params_.empty())
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }

  player.handleEndOfTurnTraits(game);
  player.setRedraw(true);
  return true;
}
