#include "Spell.hpp"
#include <iostream>


Spell::Spell(const std::string& card_ID, const std::string& card_name, int mana_cost, SpellType type, bool variableCost)
  : Card(card_ID, card_name, mana_cost)
  , type_(type)
{
}

Spell::~Spell() = default;

//this is not needed  todo look at whats needed here and if
void Spell::getInfo() const
{ //this line was stolen from @b
  std::cout << card_name_ << " [" << card_ID_ << "] (" << mana_cost_ << " mana)\n";
  std::cout << "Type: Spell (";
  switch(type_)
  {
    case SpellType::GENERAL:
      std::cout << "General";
      break;
    case SpellType::TARGET:
      std::cout << "Target";
      break;
    case SpellType::GRAVEYARD:
      std::cout << "Graveyard";
      break;
  }
  std::cout << ")\n";
}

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
