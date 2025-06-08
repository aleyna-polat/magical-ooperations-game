#ifndef SPELLGENERAL_HPP
#define SPELLGENERAL_HPP

#include "Spell.hpp"
#include <memory>

class GeneralSpell : public Spell
{
public:
  GeneralSpell(const std::string &card_ID, const std::string &card_name, int mana_cost, bool variableCost = false);

  virtual ~GeneralSpell() override;

  void cast(Game &game, Player &caster, std::shared_ptr<Creature> target) override = 0; //saves some loc in cpp
};

#endif

