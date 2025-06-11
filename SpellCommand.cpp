#include "SpellCommand.hpp"
#include "Card.hpp"
#include "CardMarket.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "SpellGeneral.hpp"
#include "SpellGraveyard.hpp"
#include "SpellTarget.hpp"
#include <algorithm>
#include <regex>
#include <string>
#include <vector>

SpellCommand::SpellCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool SpellCommand::execute(Game &game, Player &player)
{
  if (params_.size() == 0)
  {
    game.printMessage("E_MISSING_CARD");
    return false;
  }

  std::string card_id_str = params_[0];
  std::transform(card_id_str.begin(), card_id_str.end(), card_id_str.begin(),
                 [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
  // int card_id = std::stoi(card_id_str);

  auto test_card = CardMarket::makeCard(card_id_str);
  if (test_card == nullptr)
  {
    game.printMessage("E_INVALID_CARD");
    return false;
  }

  auto card_ptr = player.getHand().getCard(card_id_str);

  if (card_ptr == nullptr)
  {
    game.printMessage("E_NOT_IN_HAND");
    return false;
  }

  if (card_ptr->isCreature())
  {
    game.printMessage("E_NOT_SPELL");
    return false;
  }

  auto spell = std::dynamic_pointer_cast<Spell>(card_ptr);
  if (spell == nullptr)
  {
    game.printMessage("E_NOT_SPELL");
    return false;
  }

  SpellType type = getSpellType(card_ptr);



  if (type == SpellType::TARGET || type == SpellType::GRAVEYARD)
  {
    if (params_.size() != 2)
    {
      game.printMessage("E_INVALID_PARAM_COUNT_SPELL");
      return false;
    }
    std::string target_or_graveyard_str = params_[1]; // for later so we only do this once
    std::transform(target_or_graveyard_str.begin(), target_or_graveyard_str.end(), target_or_graveyard_str.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

    if (type == SpellType::TARGET)
    {
      return handleTargetSpell(player, card_ptr, spell, game, target_or_graveyard_str);
    }

    if (type == SpellType::GRAVEYARD)
    {
      return handleGraveyardSpell(player, card_ptr, spell, game, target_or_graveyard_str);
    }
  }

  if (type == SpellType::GENERAL)
  {
    return handleGeneralSpell(player, card_ptr, spell, game);
  }

  return false;
}

SpellType SpellCommand::getSpellType(const std::shared_ptr<Card> &card)
{
  SpellType type;

  if (std::dynamic_pointer_cast<TargetSpell>(card) != nullptr)
  {
    type = SpellType::TARGET;
    return type;
  }
  else if (std::dynamic_pointer_cast<GeneralSpell>(card) != nullptr)
  {
    type = SpellType::GENERAL;
    return type;
  }
  else
  {
    type = SpellType::GRAVEYARD;
    return type;
  }
}

bool SpellCommand::handleTargetSpell(Player& player, std::shared_ptr<Card> card, std::shared_ptr<Spell> spell,
                                     Game& game, std::string target_str)
{
    const std::regex field("O?(F|B)[1-7]");
    if (!std::regex_match(target_str, field))
    {
      game.printMessage("E_INVALID_SLOT");
      return false;
    }

    Player *target_site_player = &player;
    std::shared_ptr<Creature> target_creature;
    bool hit_enemy_side = false;
    char field_to_hit = 'a';
    int slot = 0;

    if (target_str[0] == 'O')
    {
      hit_enemy_side = true;
      field_to_hit = target_str[1];
      char slot_c = target_str[2];
      std::string slot_s(1, slot_c);
      slot = std::stoi(slot_s);
      slot -= 1;
    }
    else
    {
      hit_enemy_side = false;
      field_to_hit = target_str[0];
      char slot_c = target_str[1];
      std::string slot_s(1, slot_c);
      slot = std::stoi(slot_s);
      slot -= 1;
    }
    if (hit_enemy_side)
    {
      if (&player == game.getPlayer1().get())
      {
        target_site_player = game.getPlayer2().get();
      }
      else
      {
        target_site_player = game.getPlayer1().get();
      }
    }

    if (field_to_hit == 'B')
    {
      target_creature = target_site_player->getBattleCreature(slot);
    }
    if (field_to_hit == 'F')
    {
      target_creature = target_site_player->getFieldCreature(slot);
    }
    if (target_creature == nullptr)
    {
      game.printMessage("E_TARGET_EMPTY");
      return false;
    }

    int mana = player.getMana();
    int mana_cost = card->getManaCost();

    if (mana_cost == -1)
    {
      auto t_spell = std::dynamic_pointer_cast<TargetSpell>(spell);
      mana_cost = t_spell->getManaCostTarget(target_creature);
    }
    if (mana < mana_cost)
    {
      game.printMessage("E_NOT_ENOUGH_MANA");
      return false;
    }

    auto t_spell = std::dynamic_pointer_cast<TargetSpell>(spell);
    t_spell->cast(game, player, target_creature);
    player.getHandNonConst().removeCard(card);
    player.reduceMana(mana_cost);
    player.setRedraw(true);
    return false;
}

bool SpellCommand::handleGraveyardSpell(Player& player, std::shared_ptr<Card> card, std::shared_ptr<Spell> spell,
                                        Game& game, std::string gravy_groovey_str)
{
  auto creature = player.getGraveyardNonConst().getCard(gravy_groovey_str);
  if (creature == nullptr)
  {
    game.printMessage("E_NOT_IN_GRAVEYARD");
    return false;
  }

  int cost = card->getManaCost();  
  if(cost == -1)
  {
    cost = ((creature->getManaCost() + 1)/ 2);
  }

  if (player.getMana() < cost)
  {
    game.printMessage("E_NOT_ENOUGH_MANA");
    return false;
  }
  auto grave_spell = std::dynamic_pointer_cast<GraveyardSpell>(spell);

  grave_spell->cast(game, player, creature);

  player.getHandNonConst().removeCard(card);

  player.reduceMana(cost);
  player.setRedraw(true);
  return false;
}

bool SpellCommand::handleGeneralSpell(Player& player, std::shared_ptr<Card> card, std::shared_ptr<Spell> spell,
                                      Game& game)
{
    if (params_.size() != 1)
    {
      game.printMessage("E_INVALID_PARAM_COUNT_SPELL");
      return false;
    }
    if (player.getMana() < card->getManaCost())
    {
      game.printMessage("E_NOT_ENOUGH_MANA");
      return false;
    }

    auto g_spell = std::dynamic_pointer_cast<GeneralSpell>(spell);

    g_spell->cast(game, player, nullptr);

    player.getHandNonConst().removeCard(card);

    player.reduceMana(card->getManaCost());
    player.setRedraw(true);
    return false;
}