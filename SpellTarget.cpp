#include "SpellTarget.hpp"

TargetSpell::TargetSpell(const std::string &card_ID, const std::string &card_name, int mana_cost, bool variableCost)
  : Spell(card_ID, card_name, mana_cost, SpellType::TARGET, variableCost)
{
}

TargetSpell::~TargetSpell() = default;

int TargetSpell::getManaCostTarget(std::shared_ptr<Creature> target) const
{
  return getManaCost();
}