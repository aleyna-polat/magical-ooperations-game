#ifndef CREATURE_HPP
#define CREATURE_HPP

#include "Card.hpp"
#include <set>
#include <string>
class Creature : public Card
{
private:
  const int base_attack_;
  int current_attack_;
  const int base_health_;
  int current_health_;
  const std::set<std::string> base_traits_;
  std::set<std::string> current_traits_;
  int round_played_ = -1;

public:
  Creature(const std::string &card_ID, const std::string &card_name, int mana_cost, int base_attack, int base_health,
           const std::set<std::string> &base_traits);
  virtual ~Creature() override;

  int getCurrentAttack() const;
  int getCurrentHealth() const;
  int getBaseHealth() const;
  void setHealthToBase();
  int getBaseAttack() const;
  const std::set<std::string> &getBaseTraits() const;

  const std::set<std::string> &getCurrentTraits() const;
  bool hasTrait(const std::string &trait);
  void addTrait(const std::string &trait);
  bool removeTrait(const std::string &trait);

  void takeDamage(int damage_tagen); // maybe leave out see if using setcurrhealth is better?
  void heal(int amount);
  void attack(Creature &target); // same also getcurrattack or this, depends on game implementation

  void printCardAtLine(int line) const;
  bool isCreature() const override;

  std::string getStatString() const override;
  std::string getTraitString() const override;

  void resetToBase();
  void printCreatureAtLine(int line) const;

  void setRoundPlayed(int round);
  int getRoundPlayed() const;

  void increaseAttack(int amount);
  void setCurrentHealth(int value);
  void setCurrentAttack(int value);

};

#endif // !CREATURE_HPP
