#include "HandCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Hand.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
HandCommand::HandCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool HandCommand::execute(Game &game, Player &player)
{
  if (!params_.empty())
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }

  game.printMessage("D_BOARDER_HAND");

  if (!player.getHand().isEmpty())
  {
    player.getHand().printHand();
  }

  game.printMessage("D_BORDER_D");
  return false;
}
