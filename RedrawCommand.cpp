#include "RedrawCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

#define MIN_HAND_CARDS (2)

RedrawCommand::RedrawCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool RedrawCommand::execute(Game &game, Player &player)
{
  if (!params_.empty())
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }
  if (!player.canRedraw())
  {
    game.printMessage("E_REDRAW_DISABLED");
    return false;
  }
  if (player.getHand().getHandCardCount() < MIN_HAND_CARDS)
  {
    game.printMessage("E_REDRAW_NOT_ENOUGH_CARDS");
    return false;
  }

  if (!player.executeRedraw())
  {
    game.setGameEnding(true);
    return true;
  }

  return false;

  return false;
}
