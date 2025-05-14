#ifndef SPELL_HPP
#define SPELL_HPP

#include "Card.hpp"
#include <string>
#include <vector>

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
  Spell(const std::string& card_ID, const std::string& card_name, int mana_cost,
        SpellType type, bool variableCost = false); //todo varcost this is to get rid of err

  virtual ~Spell() override;


  void getInfo() const override;
  bool isCreature() const override;
  std::string getTraitString() const override;
  std::string getStatString() const override;

  //virtual bool cast(player game target ???); //todo
};

#endif