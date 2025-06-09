#include "CreatureCommand.hpp"
#include "Card.hpp"
#include "CardMarket.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <algorithm>
#include <memory>
#include <regex>
#include <string>
#include <vector>
CreatureCommand::CreatureCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool CreatureCommand::execute(Game &game, Player &player)
{
  if (params_.size() != 2)
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }
  std::string card_id = params_[0];
  std::string slot_str = params_[1];

  std::transform(card_id.begin(), card_id.end(), card_id.begin(),
                 [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
  std::transform(slot_str.begin(), slot_str.end(), slot_str.begin(),
                 [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

  auto temp_card = CardMarket::makeCard(card_id);
  if (!temp_card)
  {
    game.printMessage("E_INVALID_CARD");
    return false;
  }

  const std::regex pattern("O?(F|B)[1-7]");
  if (!std::regex_match(slot_str, pattern))
  {
    game.printMessage("E_INVALID_SLOT");
    return false;
  }

  auto chosen_card = player.getHand().getCard(card_id);
  if (!chosen_card)
  {
    game.printMessage("E_NOT_IN_HAND");
    return false;
  }

  if (!chosen_card->isCreature())
  {
    game.printMessage("E_NOT_CREATURE");
    return false;
  }

  std::regex own_field("F[1-7]");
  if (!std::regex_match(slot_str, own_field))
  {
    game.printMessage("E_NOT_IN_FIELD");
    return false;
  }
  std::string c_slot = slot_str.substr(1);
  int slot = std::stoi(c_slot) - 1;
  if (player.getFieldZone()[slot])
  {
    game.printMessage("E_FIELD_OCCUPIED");
    return false;
  }

  if (chosen_card->getManaCost() > player.getMana())
  {
    game.printMessage("E_NOT_ENOUGH_MANA");
    return false;
  }

  std::string card_message_key = "I_" + chosen_card->getCardID();
  game.printMessage(card_message_key);
  player.playCreature(chosen_card, slot, game);
  player.setRedraw(true);
  return false;
}
