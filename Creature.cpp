#include "Creature.hpp"
#include "Card.hpp"
#include <iostream>
#include <set>
#include <string>
Creature::Creature(const std::string &card_ID, const std::string &card_name, int mana_cost, int base_attack,
                   int base_health, const std::set<std::string> &base_traits)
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

void Creature::setHealthToBase()
{
  current_health_ = base_health_;
}

int Creature::getCurrentHealth() const
{
  return current_health_;
}

const std::set<std::string> &Creature::getCurrentTraits() const
{
  return current_traits_;
}

bool Creature::hasTrait(const std::string &trait)
{
  return current_traits_.count(trait);
}

void Creature::addTrait(const std::string &trait)
{
  current_traits_.insert(trait);
}

bool Creature::removeTrait(const std::string &trait)
{
  return current_traits_.erase(trait);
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
  if (current_traits_.empty())
  {
    return "     ";
  }

  std::string trait_string_result = "";

  for (const auto &current_trait : current_traits_)
  {
    if (trait_string_result.length() == 5)
    {
      break;
    }
    if (trait_string_result.length() == 4 && (current_traits_.size() > 5))
    {
      trait_string_result += '+';
    }
    else if (trait_string_result.length() < 5)
    {
      trait_string_result += current_trait[0];
    }
  }

  while (trait_string_result.length() < 5)
  {
    trait_string_result += ' ';
  }
  return trait_string_result;
}

int Creature::getBaseHealth() const
{
  return base_health_;
}

int Creature::getBaseAttack() const
{
  return base_attack_;
}

const std::set<std::string> &Creature::getBaseTraits() const
{
  return base_traits_;
}

void Creature::resetToBase()
{
  current_attack_ = base_attack_;
  current_health_ = base_health_;
  current_traits_ = base_traits_;
}

void Creature::printCreatureAtLine(int line) const
{
  std::cout << line << "         ";
  /*
  std::array<std::string, 4> array;
  std::string current_str = "_____M";
  if (hasVariablemanaCost())
  {
    current_str += "XX"; // for variable mnana no number prints
  }
  else
  {
    int cost = getManaCost();
    if (cost < 10)
      current_str += '0';
    current_str += std::to_string(cost);
  }
  array[0] = current_str;

  std::string id = getCardID();
  while (id.size() < 5) // id is a str not a numnber see assignment sheet
  {
    id.push_back(' ');
  }
  array[1] = "| " + id + " |";

  std::string line_three = getTraitString();
  array[2] = "| " + line_three + " |";

  std::string bottom_line = getStatString();
  array[3] = "| " + bottom_line + " |";

  if (line >= 0 && line < 4)
  {
    std::cout << array[line];
  }
  */
}

void Creature::setRoundPlayed(int round)
{
  round_played_ = round;
}

int Creature::getRoundPlayed() const
{
  return round_played_;
}