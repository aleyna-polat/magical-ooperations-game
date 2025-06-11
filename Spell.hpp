#ifndef SPELL_HPP
#define SPELL_HPP

#include "Card.hpp"
#include <memory>
#include <string>

class Game;
class Player;
class Creature;

enum class SpellType
{
  GENERAL,
  TARGET,
  GRAVEYARD
};

class Spell : public Card
{
private:
  SpellType type_;

public:
  Spell(const std::string &card_ID, const std::string &card_name, int mana_cost, SpellType type, bool);
  virtual ~Spell() override;

  bool isCreature() const override;
  std::string getTraitString() const override;
  std::string getStatString() const override;
  SpellType getType() const;

  virtual void cast(Game &, Player &, std::shared_ptr<Creature>)
  {
  }
};

#endif
