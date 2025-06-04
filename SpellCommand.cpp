#include "SpellCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "CardMarket.hpp"
#include "Card.hpp"
#include "SpellTarget.hpp"
#include "SpellGraveyard.hpp"
#include "SpellGeneral.hpp"
#include <string>
#include <vector>
#include <algorithm>
#include <regex>

SpellCommand::SpellCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool SpellCommand::execute(Game &game, Player &player)
{
  if(params_.size() == 0)
  {
    game.printMessage("E_MISSING_CARD");
    return false;
  }

  std::string card_id_str = params_[0];
  std::transform(card_id_str.begin(), card_id_str.end(), card_id_str.begin(),
                 [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
  //int card_id = std::stoi(card_id_str);

  std::unique_ptr<Card> test_card = CardMarket::makeCard(card_id_str);
  if(test_card == NULL)
  {
    game.printMessage("E_INVALID_CARD");
    return false; 
  }

  Card* card_ptr = player.getHand().getCard(card_id_str);

  if(card_ptr == NULL)
  {
    game.printMessage("E_NOT_IN_HAND");
    return false;
  }

  if(card_ptr->isCreature())
  {
    game.printMessage("E_NOT_SPELL");
    return false;     
  }

  Spell* spell = dynamic_cast<Spell*>(card_ptr);
  if(spell == NULL)
  {
    game.printMessage("E_NOT_SPELL");
    return false;
  }

  SpellType type;

  if(dynamic_cast<TargetSpell*>(card_ptr) != NULL)
  {
    type = SpellType::TARGET;
  }
  else if(dynamic_cast<GeneralSpell*>(card_ptr) != NULL)
  {
    type = SpellType::GENERAL;
  }
  else if (dynamic_cast<GraveyardSpell*>(card_ptr) != NULL)
  {
    type = SpellType::GRAVEYARD;
  }
  else
  {
    game.printMessage("E_NOT_SPELL"); //maybe? not sure how strong this implementation is for now tbh todo
    return false;
  }
  
  if(type == SpellType::TARGET || type == SpellType::GRAVEYARD)
  {
    if(params_.size() != 2)
    {
      game.printMessage("E_INVALID_PARAM_COUNT_SPELL");
      return false;
    }
    std::string target_or_graveyard_str = params_[1]; //for later so we only do this once
    std::transform(target_or_graveyard_str.begin(), target_or_graveyard_str.end(), target_or_graveyard_str.begin(),
                [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    
    if(type == SpellType::TARGET)
    {
      const std::regex field("O?(F|B)[1-7]");
      if(!std::regex_match(target_or_graveyard_str, field))
      {
        game.printMessage("E_INVALID_SLOT");
        return false;
      }

      //todo E_TARGET_EMPTY check 
      //diff between own field/oponent etc this probably takes a few loc
    }

    if(type == SpellType::GRAVEYARD)
    {
      Creature* creature = player.getGraveyard().getCard(target_or_graveyard_str);
      if(creature == NULL)
      {
        game.printMessage("E_NOT_IN_GRAVEYARD");
        return false;
      }
    }
  }

  if(type == SpellType::GENERAL)
  {
    if(params_.size() != 1)
    {
      game.printMessage("E_INVALID_PARAM_COUNT_SPELL");
      return false;
    }
  }

  int mana = player.getMana();

  if(mana < card_ptr->getManaCost())
  {
    game.printMessage("E_NOT_ENOUGH_MANA");
    return false;
  }

  return false;

}

