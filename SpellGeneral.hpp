//---------------------------------------------------------------------------------------------------------------------
//
// SpellGeneral base class for all general spells 
// meant for multiple creatures at once (not targeted)
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------


#ifndef SPELLGENERAL_HPP
#define SPELLGENERAL_HPP

#include "Spell.hpp"
#include <memory>

class GeneralSpell : public Spell
{
public:
  ///------------------------------------------------------------------------------------------------------------------
  /// @brief constuctor for general spell
  /// @param card_ID sting for card identification
  /// @param card_name string of full card name
  /// @param mana_cost cost for a cast
  /// @param variableCost bool if spell doesnt have fixed cost this is true - cost has to be manually calculated
  GeneralSpell(const std::string &card_ID, const std::string &card_name, int mana_cost, bool variableCost);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief destructor
  virtual ~GeneralSpell() override;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief cast pure virtual method, implemented in each subclass of generalspell
  /// @param game ref to game
  /// @param caster ref to player who played card
  /// @param  creature ref to affected creature, not used/irgnoired
  void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override = 0; // saves some loc in cpp
};

#endif
