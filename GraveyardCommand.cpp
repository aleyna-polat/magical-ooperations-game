#include "GraveyardCommand.hpp"
#include "Command.hpp"
#include "Creature.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <iostream>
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

  for (auto iterator = creatures_in_graveyard.rbegin(); iterator != creatures_in_graveyard.rend(); ++iterator)
  {
    const Creature *current_creature = *iterator;
    const std::string id = current_creature->getCardID();
    const std::string name = current_creature->getCardName();

    std::cout << id << " | " << name << std::endl;
  }

  game.printMessage("<D_BORDER_D>");
  return false;
}
