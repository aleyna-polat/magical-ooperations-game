#ifndef SPELLMETEOR_HPP
#define SPELLMETEOR_HPP

#include "SpellGeneral.hpp"
#include <memory>

class Meteor : public GeneralSpell
{
public:
  Meteor();
  virtual ~Meteor() override;

  void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override;
};

#endif
