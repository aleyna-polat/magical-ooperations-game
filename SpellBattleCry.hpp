#ifndef SPELLBATTLECRY_HPP
#define SPELLBATTLECRY_HPP

#include "SpellGeneral.hpp"

class BattleCry : public GeneralSpell
{
public:
  BattleCry();
  virtual ~BattleCry() override;

  //all of users creatures get haste and temporary, also attack is raised by 3
  void cast(Game &game, Player &caster, Creature *) override;
};

#endif
