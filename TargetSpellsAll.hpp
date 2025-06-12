//---------------------------------------------------------------------------------------------------------------------
//
// header and implementation of all target spells
// as they are relatively short and quick implenetations they were done like this
// also keeps clutter down and looks nicer
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#ifndef TARGETSPELLSALL_HPP
#define TARGETSPELLSALL_HPP

#include "Creature.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "SpellTarget.hpp"

///------------------------------------------------------------------------------------------------------------------
/// @brief The Clone spell creates a copy of a target creature with the same stats and traits, and adds H and T
/// traits.
class CloneSpell : public TargetSpell
{
public:
  /// @brief Constructor for Clone spell
  CloneSpell()
    : TargetSpell("CLONE", "Clone", -1, true)
  {
  }

  /// @brief Destructor for Clone spell
  ~CloneSpell() override = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Clones the target creature and places the copy on the field with traits H and T.
  /// @param game Reference to the game
  /// @param caster Player who casts the spell
  /// @param target Creature to be cloned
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
    game.printMessage("I_CLONE");
    if (slot == -1)
    {
      return;
    }
    auto clone_card = CardMarket::makeCard(target->getCardID());
    std::shared_ptr<Creature> clone_creature = std::dynamic_pointer_cast<Creature>(clone_card);

    clone_creature->setCurrentAttack(target->getCurrentAttack());
    clone_creature->setCurrentHealth(target->getCurrentHealth());
    for (const auto &trait : target->getCurrentTraits())
    {
      clone_creature->addTrait(trait);
    }

    clone_creature->addTrait("H");
    clone_creature->addTrait("T");

    caster.placeCreatureToField(clone_creature, slot);
    caster.getCardsOnBoard().push_back(std::move(clone_card));
  }

  /// @brief Calculates mana cost based on the target creature.
  /// @param target Creature to be cloned
  /// @return Half of the target's mana cost (rounded up)
  int getManaCostTarget(std::shared_ptr<Creature> target) const override
  {
    return (target->getManaCost() + 1) / 2;
  }
};

///------------------------------------------------------------------------------------------------------------------
/// @brief The Curse spell adds the Temporary ("T") trait to a target creature. This spell's mana cost is equal to
/// the target creature's mana cost plus +1
///
class CurseSpell : public TargetSpell
{
public:
  /// @brief Constructor for Curse spell
  CurseSpell()
    : TargetSpell("CURSE", "Death Curse", -1, true)
  {
  }

  /// @brief Destructor for Curse spell
  ~CurseSpell() override = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Adds trait T to the target creature.
  /// @param game Reference to the game
  /// @param caster Player who casts the spell (unused)
  /// @param target Creature to receive the effect
  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("T");
    game.printMessage("I_CURSE");
  }

  /// @brief Calculates mana cost based on the target creature.
  /// @param target Creature to be cursed
  /// @return Target's mana cost + 1
  int getManaCostTarget(std::shared_ptr<Creature> target) const override
  {
    return target->getManaCost() + 1;
  }
};

///------------------------------------------------------------------------------------------------------------------
/// @brief The Shock spell reduces target creatures health by 1;
///
class ShockSpell : public TargetSpell
{
public:
  /// @brief Constructor for Shock spell
  ShockSpell()
    : TargetSpell("SHOCK", "Shock", 1)
  {
  }

  /// @brief Destructor for Shock spell
  ~ShockSpell() override = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief reduces health by 1 of the target creature.
  /// @param game Reference to the game
  /// @param caster Player who casts the spell (unused)
  /// @param target Creature to receive the effect
  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    game.printMessage("I_SHOCK");
    target->takeDamage(1);
  }
};

///------------------------------------------------------------------------------------------------------------------
/// @brief The Mobilize spell increases target creatures current attack by 1 and adds Haste trait.
///
class MobilizeSpell : public TargetSpell
{
public:
  /// @brief Constructor for Mobilize spell
  MobilizeSpell()
    : TargetSpell("MOBLZ", "Mobilize", 2)
  {
  }

  /// @brief Destructor for Mobilize spell
  ~MobilizeSpell() override = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Grants +1 attack and adds trait H to the target creature.
  /// @param game Reference to the game
  /// @param caster Player who casts the spell (unused)
  /// @param target Creature to receive the effect
  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("H");
    target->increaseAttack(1);
    game.printMessage("I_MOBLZ");
  }
};

///------------------------------------------------------------------------------------------------------------------
/// @brief The Rapid Rush spell increases target creatures current attack by 2 and adds First Strike and Temporary
/// traits.
///
class RapidRushSpell : public TargetSpell
{
public:
  /// @brief Constructor for Rapid Rush spell
  RapidRushSpell()
    : TargetSpell("RRUSH", "Rapid Rush", 2)
  {
  }

  /// @brief Destructor for Rapid Rush spell
  ~RapidRushSpell() override = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Grants +2 attack and adds traits F and T to the target creature.
  /// @param game Reference to the game
  /// @param caster Player who casts the spell (unused)
  /// @param target Creature to receive the effect
  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("F");
    target->addTrait("T");
    target->increaseAttack(2);
    game.printMessage("I_RRUSH");
  }
};

///------------------------------------------------------------------------------------------------------------------
/// @brief The Shield spell increases target creatures current health by 2.
///
class ShieldSpell : public TargetSpell
{
public:
  /// @brief Constructor for Shield spell
  ShieldSpell()
    : TargetSpell("SHILD", "Shield", 2)
  {
  }

  /// @brief Destructor for Shield spell
  ~ShieldSpell() override = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Heals the target creature by 2.
  /// @param game Reference to the game
  /// @param caster Player who casts the spell (unused)
  /// @param target Creature to be healed
  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->heal(2);
    game.printMessage("I_SHILD");
  }
};

///------------------------------------------------------------------------------------------------------------------
/// @brief The Amputate spell removes the target creature's first trait in alphabetical order.
///
class AmputateSpell : public TargetSpell
{
public:
  /// @brief Constructor for Amputate spell
  AmputateSpell()
    : TargetSpell("AMPUT", "Amputate", 3)
  {
  }

  /// @brief Destructor for Amputate spell
  ~AmputateSpell() override = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Removes the first trait (alphabetically) from the target creature.
  /// @param game Reference to the game
  /// @param caster Player who casts the spell (unused)
  /// @param target Creature whose trait will be removed
  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    auto traits = target->getCurrentTraits();
    if (!traits.empty())
    {
      auto first = traits.begin();
      target->removeTrait(*first);
      game.printMessage("I_AMPUT");
    }
  }
};

///------------------------------------------------------------------------------------------------------------------
/// @brief The Final Act spell increases target creatures current attack by 3 and adds the Brutal, Haste and
/// Temporary traits
///
class FinalActSpell : public TargetSpell
{
public:
  /// @brief Constructor for Final Act spell
  FinalActSpell()
    : TargetSpell("FINAL", "Final Act", 3)
  {
  }

  /// @brief Destructor for Final Act spell
  ~FinalActSpell() override = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Increases attack by 3 and adds traits B, H, T to the target creature.
  /// @param game reference to the game
  /// @param caster Player who casts the spell (unused)
  /// @param target reference to target creature
  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("B");
    target->addTrait("H");
    target->addTrait("T");
    target->increaseAttack(3);
    game.printMessage("I_FINAL");
  }
};

///------------------------------------------------------------------------------------------------------------------
/// @brief The Loyalty spell increases target creatures current health by 1 and adds Haste trait.
///
class LoyaltySpell : public TargetSpell
{
public:
  /// @brief Constructor for Loyalty spell
  LoyaltySpell()
    : TargetSpell("LYLTY", "Loyalty", 3)
  {
  }
  /// @brief Destructor for Loyalty spell
  ~LoyaltySpell() override = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Adds traits H and heals 1 health to the target creature.
  /// @param game reference to the game
  /// @param caster Player who casts the spell (unused)
  /// @param target reference to target creature
  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("H");
    target->heal(1);
    game.printMessage("I_LYLTY");
  }
};

///------------------------------------------------------------------------------------------------------------------
/// @brief The Zombify spell adds Venomous and Undying traits to the target creature.
///
class ZombifySpell : public TargetSpell
{
public:
  /// @brief Constructor for Zombify spell
  ZombifySpell()
    : TargetSpell("ZMBFY", "Zombify", 4)
  {
  }

  /// @brief Destructor for Zombify spell
  ~ZombifySpell() override = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Adds traits V and U to the target creature.
  /// @param game reference to the game
  /// @param caster Player who casts the spell (unused)
  /// @param target reference to target creature
  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("V");
    target->addTrait("U");
    game.printMessage("I_ZMBFY");
  }
};

///------------------------------------------------------------------------------------------------------------------
/// @brief The  Bloodlust spell adds Brutal and Lifesteal traits to the target creature but creatures current health
// is reduced to half its previous value (rounded up)
class BloodlustSpell : public TargetSpell
{
public:
  /// @brief Constructor for Bloodlust spell
  BloodlustSpell()
    : TargetSpell("BLOOD", "Bloodlust", 5)
  {
  }

  /// @brief Destructor for Bloodlust spell
  ~BloodlustSpell() override = default;

  /// @brief Applies Brutal and Lifesteal traits, and sets health to half (rounded up).
  /// @param game reference to game
  /// @param player reference to caster (unused)
  /// @param target reference to target creature
  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("B");
    target->addTrait("L");
    int new_health = (target->getCurrentHealth() + 1) / 2;
    target->setCurrentHealth(new_health);
    game.printMessage("I_BLOOD");
  }
};

#endif
