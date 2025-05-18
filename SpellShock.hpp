#ifndef SHOCK_HPP
#define SHOCK_HPP

#include "SpellTarget.hpp"

class Shock : public TargetSpell
{
public:
  Shock();
  virtual ~Shock() override;

  //-1 hp for target
  void cast(Game &game, Player &caster, Creature *target) override;
};

#endif
