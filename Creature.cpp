#include "Creature.hpp"
#include "Card.hpp"
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
Creature::Creature(const std::string &card_ID, const std::string &card_name, int mana_cost, int base_attack,
                   int base_health, const std::vector<std::string> &base_traits)
  : Card(card_ID, card_name, mana_cost)
  , base_attack_(base_attack)
  , current_attack_(base_attack)
  , base_health_(base_health)
  , current_health_(base_health)
  , base_traits_(base_traits)
  , current_traits_(base_traits)
{
}

Creature::~Creature()
{
}

int Creature::getCurrentAttack()
{
  return current_attack_;
}

//<D_BORDER_INFO>
//<CARD_NAME> [<CARD_ID>] (<MANA_COST> mana)\n
// Type: Creature\n
// Base Attack: <BASE_ATTACK>\n
// Base Health: <BASE_HEALTH>\n
// Base Traits: <CARD_TRAITS>\n
//<D_BORDER_D>

void Creature::getInfo() const
{
  // i guess we will need to print the border in the command since we need access to config

  std::cout << card_name_ << " [" << card_ID_ << "] (" << mana_cost_ << ")" << std::endl;
  std::cout << "Type Creature" << std::endl;
  std::cout << "Base Attack: " << base_attack_ << std::endl;
  std::cout << "Base Health: " << base_health_ << std::endl;
  std::cout << "Base Traits: ";
  if (base_traits_.empty())
  {
    std::cout << "-" << std::endl;
    return;
  }
  for (size_t i = 0; i < base_traits_.size(); ++i)
  {
    std::string sep = i == base_traits_.size() - 1 ? "" : ", ";

    std::cout << base_traits_[i] << sep;
  }
  std::cout << std::endl;
}

void Creature::printCard() const
{
  std::cout << card_name_;
}
