#include "BattleCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <algorithm>
#include <regex>
#include <string>
#include <vector>

BattleCommand::BattleCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool BattleCommand::execute(Game &game, Player &player)
{

  if (params_.size() != 2)
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }

  // taken from creature command
  std::string field_str = params_[0];
  std::string battle_str = params_[1];

  std::transform(field_str.begin(), field_str.end(), field_str.begin(),
                 [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
  std::transform(battle_str.begin(), battle_str.end(), battle_str.begin(),
                 [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

  const std::regex field("O?F[1-7]");
  if (!std::regex_match(field_str, field))
  {
    game.printMessage("E_INVALID_SLOT");
    return false;
  }

  const std::regex battle("O?B[1-7]");
  if (!std::regex_match(battle_str, battle))
  {
    game.printMessage("E_INVALID_SLOT");
    return false;
  }

  std::regex own_field("F[1-7]");
  if (!std::regex_match(field_str, own_field))
  {
    game.printMessage("E_NOT_IN_FIELD");
    return false;
  }

  std::string f_slot = field_str.substr(1);
  int slot = std::stoi(f_slot) - 1;
  auto creature = player.getFieldCreature(slot);
  if (!creature)
  {
    game.printMessage("E_FIELD_EMPTY");
    return false;
  }

  if (creature->getRoundPlayed() == game.getRoundNumber() &&
      !(creature->hasTrait("H"))) // i think haste is the only one? todo
  {
    game.printMessage("E_CREATURE_CANNOT_BATTLE");
    return false;
  }

  std::regex own_battle("B[1-7]");
  if (!std::regex_match(battle_str, own_battle))
  {
    game.printMessage("E_NOT_IN_BATTLE");
    return false;
  }

  std::string b_slot = battle_str.substr(1);
  int slot_b = std::stoi(b_slot) - 1;
  if (player.getBattleCreature(slot_b))
  {
    game.printMessage("E_BATTLE_OCCUPIED");
    return false;
  }

  player.moveCreatureToBattle(slot, slot_b, game);

  player.setRedraw(true);
  return false; // because we want to continue the round not end
}
