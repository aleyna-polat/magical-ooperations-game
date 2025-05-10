#ifndef CREATURE_HPP
#define CREATURE_HPP

#include "Card.hpp"
#include <string>
#include <vector>
class Creature : public Card
{
private:
  const int baseAttack_;
  int currentAttack_;
  const int baseHealth_;
  int currentHealth_;
  const std::vector<std::string> baseTraits_;
  std::vector<std::string> currentTraits_;

public:
  Creature(const std::string &cardID, const std::string &cardName, int manaCost, int baseAttack, int baseHealth,
           const std::vector<std::string> &baseTraits);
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
