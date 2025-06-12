//---------------------------------------------------------------------------------------------------------------------
//
// header and implementation of all generall spells
// as they are relatively short and quick implenetations they were done like this
// also keeps clutter down and looks nicer
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------


#ifndef GENERALSPELLSALL_HPP
#define GENERALSPELLSALL_HPP

#include "Creature.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "SpellGeneral.hpp"

/// @brief casters own creatures gain haste and temporary and attack is increased by 3
class BattleCrySpell : public GeneralSpell
{
public:
  /// @brief constructor for the battlecry spell
  BattleCrySpell()
    : GeneralSpell("BTLCY", "Battle Cry", 3, false)
  {
  }

  /// @brief destructor for battlecryspell
  ~BattleCrySpell() override = default;

  /// @brief implementation of cast functionality for the battlecryspell, adds H and T and +3 attack to all own cratures
  /// @param game ref to game
  /// @param caster ref to player who casted spell
  /// @param null general spell has no targt
  void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override
  {
    game.printMessage("I_BTLCY");

    for (int i = 0; i < caster.ZONE_SIZE_; i++)
    {
      auto f_creature = caster.getFieldCreature(i);
      if (f_creature == NULL)
      {
        continue;
      }
      f_creature->addTrait("H");
      f_creature->addTrait("T");
      f_creature->increaseAttack(3);
    }
    for (int i = 0; i < caster.ZONE_SIZE_; i++)
    {
      auto b_creature = caster.getBattleCreature(i);
      if (b_creature == NULL)
      {
        continue;
      }
      b_creature->addTrait("H");
      b_creature->addTrait("T");
      b_creature->increaseAttack(3);
    }
  }
};

/// @brief all creatures on the bpard take 3 damage
class MeteorSpell : public GeneralSpell
{
public:
  /// @brief constructor for metor spell 
  MeteorSpell()
    : GeneralSpell("METOR", "Meteor", 4, false)
  {
  }

  /// @brief destdtuctor for meteor spell
  ~MeteorSpell() override = default;

  /// @brief cast implemtntation for metor spell, goes through all zones and damages creatures with 3 damage
  /// @param game ref to game
  /// @param caster ref to caster
  /// @param  null as not needed
  void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override
  {
    game.printMessage("I_METOR");
    for (int i = 0; i < caster.ZONE_SIZE_; i++)
    {
      auto f_creature_p1 = game.getPlayer1()->getFieldCreature(i);
      auto b_creature_p1 = game.getPlayer1()->getBattleCreature(i);
      auto f_creature_p2 = game.getPlayer2()->getFieldCreature(i);
      auto b_creature_p2 = game.getPlayer2()->getBattleCreature(i);

      if (f_creature_p1)
      {
        f_creature_p1->takeDamage(3);
      }
      if (b_creature_p1)
      {
        b_creature_p1->takeDamage(3);
      }
      if (f_creature_p2)
      {
        f_creature_p2->takeDamage(3);
      }
      if (b_creature_p2)
      {
        b_creature_p2->takeDamage(3);
      }
    }
  }
};

/// @brief fireball spell implenentation, all enemy creatures on board take 2 dmg
class FireballSpell : public GeneralSpell
{
public:
  /// @brief contructor for firball spell
  FireballSpell()
    : GeneralSpell("FIRBL", "Fireball", 5, false)
  {
  }

  /// @brief destructor for fireball spell
  ~FireballSpell() override = default;

  /// @brief  cast implementation for the fireball spell, enemy creatures on boad take 2 dmg
  /// @param game ref to game
  /// @param caster ref to caster
  /// @param  null because we dont need it
  void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override
  {
    game.printMessage("I_FIRBL");
    for (int i = 0; i < caster.ZONE_SIZE_; i++)
    {
      std::shared_ptr<Creature> f_creature;
      std::shared_ptr<Creature> b_creature;

      if (caster.getPlayerID() == 1)
      {
        f_creature = game.getPlayer2()->getFieldCreature(i);
        b_creature = game.getPlayer2()->getBattleCreature(i);
      }
      else
      {
        f_creature = game.getPlayer1()->getFieldCreature(i);
        b_creature = game.getPlayer1()->getBattleCreature(i);
      }
      if (f_creature)
      {
        f_creature->takeDamage(2);
      }
      if (b_creature)
      {
        b_creature->takeDamage(2);
      }
    }
  }
};

#endif
