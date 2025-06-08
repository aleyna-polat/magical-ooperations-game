#ifndef SPELLGRAVEYARD_HPP
#define SPELLGRAVEYARD_HPP

#include "Spell.hpp"
#include <memory>

class GraveyardSpell : public Spell
{
public:
  GraveyardSpell(const std::string &card_ID, const std::string &card_name, int mana_cost, bool variableCost = false);

  virtual ~GraveyardSpell() override;

  void cast(Game &game, Player &caster, std::shared_ptr<Creature> target) override = 0;
};

#endif 
