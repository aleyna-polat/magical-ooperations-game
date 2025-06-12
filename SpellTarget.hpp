//---------------------------------------------------------------------------------------------------------------------
//
// Traget spell base class for all target spells
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------


#ifndef SPELLTARGET_HPP
#define SPELLTARGET_HPP

#include "Spell.hpp"
#include <memory>

class TargetSpell : public Spell
{
public:
  ///------------------------------------------------------------------------------------------------------------------
  /// @brief const for target spell
  /// @param card_ID card id string short
  /// @param card_name card name long string full name
  /// @param mana_cost cost for the spell to cast
  /// @param variableCost if casting costs have to be calculated at runtime this is true
  TargetSpell(const std::string &card_ID, const std::string &card_name, int mana_cost, bool variableCost = false);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief destructor
  virtual ~TargetSpell() override;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief cast pvm for all target spells
  /// @param game ref to game
  /// @param caster ref to casting player
  /// @param target reff to target cretature
  void cast(Game &game, Player &caster, std::shared_ptr<Creature> target) override = 0;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief returns target creatures mana cost for calulcting the mana cost for var cost spells
  /// @param target target creature of which we wanna know cost
  /// @return int manacost off target
  virtual int getManaCostTarget(std::shared_ptr<Creature> target) const;
};

#endif
