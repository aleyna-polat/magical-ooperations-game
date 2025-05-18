#ifndef REVIVE_HPP
#define REVIVE_HPP

#include "SpellGraveyard.hpp"

class Revive : public GraveyardSpell
{
public:
  Revive();
  virtual ~Revive() override;

  //spoooooky
  void cast(Game &game, Player &caster, Creature *) override;
};

#endif
