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
  Spell(const std::string &card_ID, const std::string &card_name, int mana_cost, SpellType type,
        bool variableCost = false); // todo varcost this is to get rid of err

  virtual ~Spell() override;

  bool isCreature() const override;
  std::string getTraitString() const override;
  std::string getStatString() const override;
  SpellType getType() const;

  //add this back in when all spells are there
  //virtual void cast(Game& game, Player &player_casting_spell, Creature *target_creature) = 0;
  virtual void cast(Game&, Player&, std::shared_ptr<Creature>) //remove this when all spells are in todo
  {
  }

  // virtual bool cast(player game target ???); //todo
};

#endif
