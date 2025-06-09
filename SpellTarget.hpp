#ifndef SPELLTARGET_HPP
#define SPELLTARGET_HPP

#include "Spell.hpp"
#include <memory>
// maybe include E for no target? todo

class TargetSpell : public Spell
{
public:
  TargetSpell(const std::string &card_ID, const std::string &card_name, int mana_cost, bool variableCost = false);

  virtual ~TargetSpell() override;

  void cast(Game &game, Player &caster, std::shared_ptr<Creature> target) override = 0;

  virtual int getManaCostTarget(std::shared_ptr<Creature> target) const;
};

#endif
