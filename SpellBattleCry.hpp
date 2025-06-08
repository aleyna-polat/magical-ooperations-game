#ifndef SPELLBATTLECRY_HPP
#define SPELLBATTLECRY_HPP

#include "SpellGeneral.hpp"
#include <memory>

class BattleCry : public GeneralSpell
{
public:
  BattleCry();
  virtual ~BattleCry() override;

  //all of users creatures get haste and temporary, also attack is raised by 3
  void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override;
};

#endif
