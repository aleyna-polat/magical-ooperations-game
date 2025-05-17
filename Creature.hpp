#ifndef CREATURE_HPP
#define CREATURE_HPP

#include "Card.hpp"
#include <string>
#include <vector>
class Creature : public Card
{
private:
  const int base_attack_;
  int current_attack_;
  const int base_health_;
  int current_health_;
  const std::vector<std::string> base_traits_;
  std::vector<std::string> current_traits_;

public:
  Creature(const std::string &card_ID, const std::string &card_name, int mana_cost, int base_attack, int base_health,
           const std::vector<std::string> &base_traits);
  virtual ~Creature() override;

  int getCurrentAttack() const;
  void setCurrentHealth(int health_to_add); // use neg if you want to subtract
  int getCurrentHealth() const;
  int getBaseHealth() const;
  void setHealthToBase();
  int getBaseAttack() const;
  const std::vector<std::string> &getBaseTraits() const;

  const std::vector<std::string> &getCurrentTraits() const;
  bool hasTrait(const std::string &trait);
  bool addTrait(const std::string &trait);
  bool removeTrait(const std::string &trait);

  void takeDamage(int damage_tagen); // maybe leave out see if using setcurrhealth is better?
  void heal(int amount);
  void attack(Creature &target); // same also getcurrattack or this, depends on game implementation

  void printCardAtLine(int line) const;
  bool isCreature() const override;

  std::string getStatString() const override;
  std::string getTraitString() const override;

  void resetToBase();
};

#endif // !CREATURE_HPP
