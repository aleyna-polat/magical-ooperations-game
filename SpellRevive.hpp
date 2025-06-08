#ifndef REVIVE_HPP
#define REVIVE_HPP

#include "SpellGraveyard.hpp"
#include <memory>

class Revive : public GraveyardSpell
{
public:
  Revive();
  virtual ~Revive() override;

  //spoooooky
  void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override;
};

#endif
