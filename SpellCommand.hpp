//---------------------------------------------------------------------------------------------------------------------
//
// Implements spell command, mainly checks errors if player is allowed to play spell the way they did
// and if the current state of the game lets them play the card, casts spell if checks pass
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------


#ifndef SPELL_COMMAND_HPP
#define SPELL_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class SpellCommand : public Command
{
public:
  ///-------------------------------------------------------------------------------------------------------------------
  /// @brief constructor for spellcommand class
  /// @param params vector of strings containing information which spell should be cast and sometimes the target
  SpellCommand(const std::vector<std::string> &params);

  ///-------------------------------------------------------------------------------------------------------------------
  /// @brief checks player input against requirements and if fitting will call cast on the spell specified
  ///        checks for: missing card/zero params, correct card id string, card not in hand, cards isnt a spell
  ///                    then again checks param count against the spell subtype
  /// @param game ref to game
  /// @param player ref to casting player
  /// @return false as this is used to continue game turn, we return false either way as spell isnt turn ending
  bool execute(Game &game, Player &player);

private:
  ///-------------------------------------------------------------------------------------------------------------------
  /// @brief checks and returns card type by trying to use a cast
  /// @param card shared pointer to card in hand
  /// @return type of spell player is trying to cast
  SpellType getSpellType(const std::shared_ptr<Card> &card);

  ///-------------------------------------------------------------------------------------------------------------------
  /// @brief function to futher check the requirements of target spell
  ///        if it can be played it calls cast removes card from hand and reduces mana accordingly
  /// @param player ref to player casting spell
  /// @param card ref to spellcard being cast as card
  /// @param spell ref to essentially same spellcard but allready casted to spell type
  /// @param game ref to game
  /// @param target_str the string from position [1] in the player input params vector
  /// @return we always return false as we keep turn going either way
  bool handleTargetSpell(Player &player, std::shared_ptr<Card> card, std::shared_ptr<Spell> spell, Game &game,
                         std::string target_str);

  ///-------------------------------------------------------------------------------------------------------------------
  /// @brief further checks requirements specific to a graveyard spell subytpe
  ///        casts if applicable and again removes card from hand and ruduces mana
  /// @param player ref to player
  /// @param card ref to spellcard being cast as card
  /// @param spell ref to essentially same spellcard but allready casted to spell type
  /// @param game ref to game
  /// @param gravy_groovey_str string to id the card we wanna get from graveyard
  /// @return again always evals to false
  bool handleGraveyardSpell(Player &player, std::shared_ptr<Card> card, std::shared_ptr<Spell> spell, Game &game,
                            std::string gravy_groovey_str);

  ///-------------------------------------------------------------------------------------------------------------------
  /// @brief further checks requirements specific to general spell subytpe
  ///        casts if applicable and again removes card from hand and ruduces mana
  /// @param player ref to player
  /// @param card ref to spellcard being cast as card
  /// @param spell ref to essentially same spellcard but allready casted to spell type
  /// @param game ref to game
  /// @return again always false
  bool handleGeneralSpell(Player &player, std::shared_ptr<Card> card, std::shared_ptr<Spell> spell, Game &game);
};

#endif // !SPELL_COMMAND_HPP
