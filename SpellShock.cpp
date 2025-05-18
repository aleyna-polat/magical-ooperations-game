
#include "SpellShock.hpp"
#include "Creature.hpp"

Shock::Shock()
  : TargetSpell("SHOCK", "Shock", 1)
{
}

Shock::~Shock() = default;

void Shock::cast(Game &, Player &, Creature *target)
{
  if(target != NULL)
  {
    target->takeDamage(1);
  }
  else
  {
    //todo error throw?
  }
  
}
