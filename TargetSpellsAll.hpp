#ifndef TARGETSPELLSALL_HPP
#define TARGETSPELLSALL_HPP

#include "Creature.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "SpellTarget.hpp"

// this one is *special*
class CloneSpell : public TargetSpell
{
public:
  CloneSpell()
    : TargetSpell("CLONE", "Clone", -1, true)
  {
  }

  ~CloneSpell() override = default;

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

  int getManaCostTarget(std::shared_ptr<Creature> target) const override
  {
    return (target->getManaCost() + 1) / 2;
  }
};

// target gets T, mana cost is creature cost +1
class CurseSpell : public TargetSpell
{
public:
  CurseSpell()
    : TargetSpell("CURSE", "Death Curse", -1, true)
  {
  }

  ~CurseSpell() override = default;

  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("T");
    game.printMessage("I_CURSE");
  }

  int getManaCostTarget(std::shared_ptr<Creature> target) const override
  {
    return target->getManaCost() + 1;
  }
};

// target -1hp
class ShockSpell : public TargetSpell
{
public:
  ShockSpell()
    : TargetSpell("SHOCK", "Shock", 1)
  {
  }

  ~ShockSpell() override = default;

  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    game.printMessage("I_SHOCK");
    //      printf("\nwe are after print\n");
    target->takeDamage(1);
    //      printf("\nwe are after take damage\n");
  }
};

// target +H and curr attack -1
class MobilizeSpell : public TargetSpell
{
public:
  MobilizeSpell()
    : TargetSpell("MOBLZ", "Mobilize", 2)
  {
  }

  ~MobilizeSpell() override = default;

  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("H");
    target->increaseAttack(1);
    game.printMessage("I_MOBLZ");
  }
};

// taregt gets Firststrike and T and attack +2
class RapidRushSpell : public TargetSpell
{
public:
  RapidRushSpell()
    : TargetSpell("RRUSH", "Rapid Rush", 2)
  {
  }

  ~RapidRushSpell() override = default;

  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("F");
    target->addTrait("T");
    target->increaseAttack(2);
    game.printMessage("I_RRUSH");
  }
};

// target +2hp
class ShieldSpell : public TargetSpell
{
public:
  ShieldSpell()
    : TargetSpell("SHILD", "Shield", 2)
  {
  }

  ~ShieldSpell() override = default;

  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->heal(2);
    game.printMessage("I_SHILD");
  }
};

// targets first trait in alphabet order is rem
class AmputateSpell : public TargetSpell
{
public:
  AmputateSpell()
    : TargetSpell("AMPUT", "Amputate", 3)
  {
  }

  ~AmputateSpell() override = default;

  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    auto traits = target->getCurrentTraits();
    if (!traits.empty())
    {
      auto first = traits.begin();
      target->removeTrait(*first);
      game.printMessage("I_AMPUTATE");
    }
  }
};

// target H B and T and +3 attack
class FinalActSpell : public TargetSpell
{
public:
  FinalActSpell()
    : TargetSpell("FINAL", "Final Act", 3)
  {
  }

  ~FinalActSpell() override = default;

  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("B");
    target->addTrait("H");
    target->addTrait("T");
    target->increaseAttack(3);
    game.printMessage("I_FINAL");
  }
};

//+H and +1hp
class LoyaltySpell : public TargetSpell
{
public:
  LoyaltySpell()
    : TargetSpell("LYLTY", "Loyalty", 3)
  {
  }

  ~LoyaltySpell() override = default;

  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("H");
    target->heal(1);
    game.printMessage("I_LYLTY");
  }
};

//+V and Undying
class ZombifySpell : public TargetSpell
{
public:
  ZombifySpell()
    : TargetSpell("ZMBFY", "Zombify", 4)
  {
  }

  ~ZombifySpell() override = default;

  void cast(Game &game, Player &, std::shared_ptr<Creature> target) override
  {
    target->addTrait("V");
    target->addTrait("U");
    game.printMessage("I_ZMBFY");
  }
};

//+B and +Livesteal and health is halfed (rounded up bruh)
class BloodlustSpell : public TargetSpell
{
public:
  BloodlustSpell()
    : TargetSpell("BLOOD", "Bloodlust", 5)
  {
  }

  ~BloodlustSpell() override = default;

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
