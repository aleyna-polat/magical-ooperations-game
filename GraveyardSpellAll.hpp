#ifndef GRAVEYARDSPELLALL_HPP
#define GRAVEYARDSPELLALL_HPP

#include "Creature.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "SpellGraveyard.hpp"

class HeroicMemorySpell : public GraveyardSpell
{
public:
  HeroicMemorySpell()
    : GraveyardSpell("MEMRY", "Heroic Memory", -1, true)
  {
  }

  ~HeroicMemorySpell() override = default;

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

    if(slot == -1)
    {
      return;
    }

    caster.getGraveyardNonConst().removeCard(target.get()); //todo shared ptr
    field_zone[slot] = target;    

    target->resetToBase();
    target->addTrait("H");
    target->addTrait("T");
    target->setRoundPlayed(game.getCurrentRound());
  }
  
};

class ReviveSpell : public GraveyardSpell
{
public:
  ReviveSpell()
    : GraveyardSpell("REVIV", "Revive", 2, false)
  {
  }

  ~ReviveSpell() override = default;

  void cast(Game &game, Player &caster, std::shared_ptr<Creature> target) override
  {
    game.printMessage("I_REVIV");
    caster.getGraveyardNonConst().removeCard(target.get()); //todo shared ptr
    target->resetToBase();
    caster.getHandNonConst().addCard(target);

  }
  
};





#endif