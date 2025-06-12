//---------------------------------------------------------------------------------------------------------------------
//
// header and implementation of all graveyard spells
// as they are relatively short and quick implenetations they were done like this
// also keeps clutter down and looks nicer
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#ifndef GRAVEYARDSPELLALL_HPP
#define GRAVEYARDSPELLALL_HPP

#include "Creature.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "SpellGraveyard.hpp"

/// @brief heroic memory spell class moves creature from graveyard to field zone and adds traits H and T
class HeroicMemorySpell : public GraveyardSpell
{
public:
  /// @brief constructor for heroic mem spell
  HeroicMemorySpell()
    : GraveyardSpell("MEMRY", "Heroic Memory", -1, true)
  {
  }

  /// @brief destructor for heroic mem spell
  ~HeroicMemorySpell() override = default;

  /// @brief finds free field zone slot and then revives target from graveyard ading traits T and H
  /// @param game ref to game
  /// @param caster ref to casting player
  /// @param target ref to target creature
  void cast(Game &game, Player &caster, std::shared_ptr<Creature> target) override
  {
    auto &field_zone = caster.getFieldZone();
    int slot = -1;
    for (auto i = 0; i < caster.ZONE_SIZE_; ++i)
    {
      if (!field_zone[i])
      {
        slot = i;
        break;
      }
    }
    game.printMessage("I_MEMRY");

    if (slot == -1)
    {
      return;
    }

    caster.getGraveyardNonConst().removeCard(target.get()); // todo shared ptr
    field_zone[slot] = target;

    target->resetToBase();
    target->addTrait("H");
    target->addTrait("T");
    target->setRoundPlayed(game.getCurrentRound());
  }
};

/// @brief implementation for the revive spell class, moves creature from graveyard into players hand
class ReviveSpell : public GraveyardSpell
{
public:
  /// @brief const for class
  ReviveSpell()
    : GraveyardSpell("REVIV", "Revive", 2, false)
  {
  }

  /// @brief dest for class
  ~ReviveSpell() override = default;

  /// @brief removes card from graveard and adds it to hand, also resets stats
  /// @param game ref to game
  /// @param caster ref to player casting
  /// @param target ref to graveyard target
  void cast(Game &game, Player &caster, std::shared_ptr<Creature> target) override
  {
    game.printMessage("I_REVIV");
    caster.getGraveyardNonConst().removeCard(target.get()); // todo shared ptr
    target->resetToBase();
    caster.getHandNonConst().addCard(target);
  }
};

#endif