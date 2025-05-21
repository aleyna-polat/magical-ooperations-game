#include "InfoCommand.hpp"
#include "CardMarket.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "Spell.hpp"
#include "Utils.hpp"
#include <cctype>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
InfoCommand::InfoCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool InfoCommand::execute(Game &game, Player &player)
{
  (void)player;

  if (params_.size() != 1)
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }

  std::string card_id = params_[0];
  for (char &c : card_id)
  {
    c = toupper(c);
  }

  std::unique_ptr<Card> card_ptr = CardMarket::makeCard(card_id);

  if (!card_ptr)
  {
    game.printMessage("E_INVALID_CARD");
    return false;
  }

  //<D_BORDER_INFO>
  //<CARD_NAME> [<CARD_ID>] (<MANA_COST> mana)\n
  // Type: Creature\n
  // Base Attack: <BASE_ATTACK>\n
  // Base Health: <BASE_HEALTH>\n
  // Base Traits: <CARD_TRAITS>\n
  //<D_BORDER_D>

  game.printMessage("D_BORDER_INFO");
  std::string mana_cost_string;
  if (card_ptr->hasVariablemanaCost())
  {
    mana_cost_string = "XX";
  }
  else
  {
    mana_cost_string = std::to_string(card_ptr->getManaCost());
  }
  std::cout << card_ptr->getCardName() << " [" << card_ptr->getCardID() << "] (" << mana_cost_string << " mana)"
            << std::endl;

  if (Creature *creature = dynamic_cast<Creature *>(card_ptr.get()))
  {
    std::cout << "Type: Creature" << std::endl;
    std::cout << "Base Attack: " << creature->getBaseAttack() << std::endl;
    std::cout << "Base Health: " << creature->getBaseHealth() << std::endl;

    if (creature->getBaseTraits().empty())
    {
      std::cout << "-" << std::endl;
      game.printMessage("D_BORDER_D");
      return false;
    }
    size_t count = 0;
    std::cout << "Base Traits: ";
    for (auto current_trait : creature->getBaseTraits())
    {
      std::cout << Utils::getFullTraitName(current_trait)
                << (count == creature->getBaseTraits().size() - 1 ? "" : ", ");
    }
    std::cout << std::endl;
    game.printMessage("D_BORDER_D");
    return false;
  }

  //<D_BORDER_INFO>
  //<CARD_NAME> [<CARD_ID>] (<MANA_COST> mana)\n
  // Type: Spell\n
  // Effect: <CARD_DESCRIPTION>
  //<D_BORDER_D>

  Spell *spell = dynamic_cast<Spell *>(card_ptr.get());
  std::cout << "Type: Spell" << std::endl;

  std::string effect_description = game.getConfig().getMessage("D_" + spell->getCardID());
  std::cout << "Effect: " << effect_description;
  game.printMessage("D_BORDER_D");

  return false;
}
