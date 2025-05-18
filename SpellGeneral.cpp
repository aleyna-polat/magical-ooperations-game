#include "SpellGeneral.hpp"

GeneralSpell::GeneralSpell(const std::string &card_ID, const std::string &card_name, int mana_cost, bool variableCost)
  : Spell(card_ID, card_name, mana_cost, SpellType::GENERAL, variableCost)
{
}

GeneralSpell::~GeneralSpell() = default;
