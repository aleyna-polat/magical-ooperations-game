#ifndef TARGETSPELLSALL_HPP
#define TARGETSPELLSALL_HPP

#include "Creature.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "SpellTarget.hpp"

//this one is *special*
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
    }
};


//target gets T, mana cost is creature cost +1
class CurseSpell : public TargetSpell
{
  public:
    CurseSpell()
      : TargetSpell("CURSE", "Death Curse", -1, true)
    {
    }

    ~CurseSpell() override = default;

    void cast(Game &, Player &, std::shared_ptr<Creature> target) override
    {
    }
};

//target -1hp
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

//target +H and curr attack -1
class MobilizeSpell : public TargetSpell
{
  public:
    MobilizeSpell()
      : TargetSpell("MOBLZ", "Mobilize", 2)
    {
    }

    ~MobilizeSpell() override = default;

    void cast(Game &, Player &, std::shared_ptr<Creature> target) override
    {
    }
};

//taregt gets Firststrike and T and attack +2
class RapidRushSpell : public TargetSpell
{
  public:
    RapidRushSpell()
      : TargetSpell("RRUSH", "Rapid Rush", 2)
    {
    }

    ~RapidRushSpell() override = default;

    void cast(Game &, Player &, std::shared_ptr<Creature> target) override
    {
    }
};


//target +2hp
class ShieldSpell : public TargetSpell
{
  public:
    ShieldSpell()
      : TargetSpell("SHILD", "Shield", 2)
    {
    }

    ~ShieldSpell() override = default;

    void cast(Game &, Player &, std::shared_ptr<Creature> target) override
    {
    }
};

//targets first trait in alphabet order is rem
class AmputateSpell : public TargetSpell
{
  public:
    AmputateSpell()
      : TargetSpell("AMPUT", "Amputate", 3)
    {
    }

    ~AmputateSpell() override = default;

    void cast(Game &, Player &, std::shared_ptr<Creature> target) override
    {
    }
};


//target H B and T and +3 attack
class FinalActSpell : public TargetSpell
{
  public:
    FinalActSpell()
      : TargetSpell("FINAL", "Final Act", 3)
    {
    }

    ~FinalActSpell() override = default;

    void cast(Game &, Player &, std::shared_ptr<Creature> target) override
    {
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

    void cast(Game &, Player &, std::shared_ptr<Creature> target) override
    {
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

    void cast(Game &, Player &, std::shared_ptr<Creature> target) override
    {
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

    void cast(Game &, Player &, std::shared_ptr<Creature> target) override
    {
    }
};

#endif
