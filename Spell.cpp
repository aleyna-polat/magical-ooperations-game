#include "Spell.hpp"
#include <string>

Spell::Spell(const std::string &card_ID, const std::string &card_name, int mana_cost, SpellType type, bool variableCost)
  : Card(card_ID, card_name, mana_cost)
  , type_(type)
{
}

Spell::~Spell() = default;

bool Spell::isCreature() const
{
  return false;
}

std::string Spell::getTraitString() const
{
  return std::string("     ");
}

std::string Spell::getStatString() const
{
  return "_______";
}

SpellType Spell::getType() const
{
  return type_;
}
