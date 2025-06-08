// BattleCry.cpp
#include "SpellBattleCry.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "Creature.hpp"

BattleCry::BattleCry()
  : GeneralSpell("BTLCY", "Battle Cry", 3)
{
}

BattleCry::~BattleCry() = default;

void BattleCry::cast(Game &game, Player &caster, std::shared_ptr<Creature> /*silence wench*/)
{
  //todo but needs set attack in creature
}


