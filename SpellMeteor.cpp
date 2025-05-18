
#include "SpellMeteor.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "Creature.hpp"

Meteor::Meteor()
  : GeneralSpell("METOR", "Meteor", 4)
{
}

Meteor::~Meteor() = default;

void Meteor::cast(Game &game, Player&, Creature*)
{
  for(int slot = 0; slot < 7; slot++)
  {
    if(Creature *creature_p1 = game.getPlayer1()->getBattleCreature(slot))
    {
      creature_p1->takeDamage(3);
    }
    if(Creature *creature_p2 = game.getPlayer2()->getBattleCreature(slot))
      creature_p2->takeDamage(3);
  }

  for(Creature *creature_p1_f : game.getPlayer1()->getFieldZone())
  {
    if(creature_p1_f) creature_p1_f->takeDamage(3);
  }
  for(Creature *creature_p2_f : game.getPlayer2()->getFieldZone())
  {
    if(creature_p2_f) creature_p2_f->takeDamage(3);
  }
}
