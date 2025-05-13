#include "GraveyardCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

GraveyardCommand::GraveyardCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool GraveyardCommand::execute(Game &game, Player &player)
{
  if (!params_.empty())
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }

  game.printMessage("<D_BORDER_GRAVEYARD>");

  const std::vector<Creature *> &creatures_in_graveyard = player.getGraveyard().getCreaturesInGraveyard();
  if (creatures_in_graveyard.empty())
  {
    game.printMessage("<D_BORDER_D>");
    return false;
  }

  game.printMessage("<D_BORDER_D>");
  return false;
}
