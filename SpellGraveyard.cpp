#include "SpellGraveyard.hpp"

GraveyardSpell::GraveyardSpell(const std::string &card_ID, const std::string &card_name, int mana_cost,
                               bool variableCost)
  : Spell(card_ID, card_name, mana_cost, SpellType::GRAVEYARD, variableCost)
{
}

GraveyardSpell::~GraveyardSpell() = default;
