#ifndef SPELLMETEOR_HPP
#define SPELLMETEOR_HPP

#include "SpellGeneral.hpp"

class Meteor : public GeneralSpell
{
public:
  Meteor();
  virtual ~Meteor() override;

  void cast(Game &game, Player &caster, Creature*) override;
};

#endif
