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

  int getCurrentAttack();
  void setCurrentHealth();
  int getCurrentHealth();
  std::vector<std::string> &getCurrentTraits();
  bool hasTrait(const std::string &trait);

  void printCard() const override;
  void getInfo() const override;
};

#endif // !CREATURE_HPP
