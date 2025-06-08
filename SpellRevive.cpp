#include "SpellRevive.hpp"
#include "Player.hpp"
#include "Graveyard.hpp"
#include "Card.hpp"

Revive::Revive()
  : GraveyardSpell("REVIV", "Revive", 2)
{
}

Revive::~Revive() = default;

void Revive::cast(Game &, Player &caster, std::shared_ptr<Creature>)
{
//
}