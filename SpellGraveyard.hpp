//---------------------------------------------------------------------------------------------------------------------
//
// Graveyard spell class base class for all graveyard spells
// interacts with graveyard creatures (bruh)
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------


#ifndef SPELLGRAVEYARD_HPP
#define SPELLGRAVEYARD_HPP

#include "Spell.hpp"
#include <memory>

class GraveyardSpell : public Spell
{
public:
  ///------------------------------------------------------------------------------------------------------------------
  /// @brief constructor for graveyard spell
  /// @param card_ID card id string 
  /// @param card_name card name, full name string
  /// @param mana_cost cost for a cast
  /// @param variableCost if true costs have to be calculated at runntime based on creature
  GraveyardSpell(const std::string &card_ID, const std::string &card_name, int mana_cost, bool variableCost);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief destructor
  virtual ~GraveyardSpell() override;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief pure virtual method forcingf subclasses to implement it themselfes
  /// @param game ref to game
  /// @param caster ref to catsing player
  /// @param target ref to target (applicable here) graveyard creature
  void cast(Game &game, Player &caster, std::shared_ptr<Creature> target) override = 0;
};

#endif
