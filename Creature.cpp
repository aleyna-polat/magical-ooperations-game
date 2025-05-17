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

int Creature::getCurrentAttack() const
{
  return current_attack_;
}

void Creature::setCurrentHealth(int health_to_add)
{
  current_health_ = (current_health_ + health_to_add);
}

void Creature::setHealthToBase()
{
  current_health_ = base_health_;
}

int Creature::getCurrentHealth() const
{
  return current_health_;
}

const std::vector<std::string> &Creature::getCurrentTraits() const
{
  return current_traits_;
}

bool Creature::hasTrait(const std::string &trait)
{
  for (const auto &current_t : current_traits_)
  {
    if (current_t == trait)
    {
      return true;
    }
  }
  return false;
}

bool Creature::addTrait(const std::string &trait)
{
  if (!hasTrait(trait))
  {
    current_traits_.push_back(trait);
    return true;
  }
  return false;
}

bool Creature::removeTrait(const std::string &trait)
{
  for (size_t i = 0; i < current_traits_.size(); i++)
  {
    if (current_traits_[i] == trait)
    {
      current_traits_.erase(current_traits_.begin() + i); // sometimes i do like c++ after all
      return true;
    }
  }
  return false;
}

void Creature::takeDamage(int damage_tagen)
{
  current_health_ = (current_health_ - damage_tagen); // todo flag die??
  if (current_health_ < 0)
  {
    current_health_ = 0;
  }
}

void Creature::heal(int amount)
{
  current_health_ = (current_health_ + amount);
}

void Creature::attack(Creature &target)
{
  target.takeDamage(current_attack_); // todo look at this for game
}

bool Creature::isCreature() const
{
  return true;
}

std::string Creature::getStatString() const
{
  std::string stat_str;
  int attack = getCurrentAttack();

  stat_str = "A";
  if (attack < 10)
  {
    stat_str += "0"; // add 0 to str if only a single number str
  }

  stat_str += std::to_string(attack);

  stat_str += "___H";

  int health = getCurrentHealth();

  if (health < 10)
  {
    stat_str += "0";
  }

  stat_str += std::to_string(health);

  return stat_str;
}

std::string Creature::getTraitString() const
{
  std::string trait_str;

  auto traits = getCurrentTraits();

  for (size_t i = 0; i < 5 && i < traits.size(); i++)
  {
    trait_str += traits[i][0];
  }

  if (traits.size() > 5)
  {
    trait_str += "+";
  }

  while (trait_str.size() < 5)
  {
    trait_str += " "; //@B i think you might need them without this sometimes? watch out todo
  }

  return trait_str;
}

int Creature::getBaseHealth() const
{
  return base_health_;
}

int Creature::getBaseAttack() const
{
  return base_attack_;
}

const std::vector<std::string> &Creature::getBaseTraits() const
{
  return base_traits_;
}

void Creature::resetToBase()
{
  current_attack_ = base_attack_;
  current_health_ = base_health_;
  current_traits_ = base_traits_;
}