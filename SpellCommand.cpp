#include "SpellCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "CardMarket.hpp"
#include "Card.hpp"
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

  if(!(player.getHand().getCard(card_id_str)))
  {
    game.printMessage("E_NOT_IN_HAND");
    return false; 
  }

  if(test_card.get()->isCreature())
  {
    game.printMessage("E_NOT_SPELL");
    return false; 
  }







}

