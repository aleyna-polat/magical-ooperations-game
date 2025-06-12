//---------------------------------------------------------------------------------------------------------------------
//
// Spell class which then subdivides into the differnet possible types of spells
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------


#ifndef SPELL_HPP
#define SPELL_HPP

#include "Card.hpp"
#include <memory>
#include <string>

class Game;
class Player;
class Creature;

/// @brief enum class for the types of spell we can have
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
  ///------------------------------------------------------------------------------------------------------------------
  /// @brief constructor for spell
  /// @param card_ID card identification string used ffor example in cardmarket
  /// @param card_name string holding the full card name
  /// @param mana_cost mana cost to cast spell
  /// @param type spelltype enum
  /// @param  null we omitted varibalecost, this got rid of warning
  Spell(const std::string &card_ID, const std::string &card_name, int mana_cost, SpellType type, bool);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief destructor of spell
  virtual ~Spell() override;


  ///------------------------------------------------------------------------------------------------------------------
  /// @brief used to diff creature and spell without casts, spell automatically means no creature
  /// @return flase
  bool isCreature() const override;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief used to get the string for printing a card at line
  /// @return string to be printed - same for all spells
  std::string getTraitString() const override;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief used to get the stat string for print card at line
  /// @return stat string for spell - same for all spells
  std::string getStatString() const override;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief returns spelltype
  /// @return SpellType of spell card
  SpellType getType() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief virtual method to cast spell later implermented in subclasses
  /// @param  game ref to current game
  /// @param  player ref to player casting/trying to cast spell
  /// @param  creature shared ptr to creature target / only applicable if garveyard or target spell type
  virtual void cast(Game &, Player &, std::shared_ptr<Creature>)
  {
  }
};

#endif
