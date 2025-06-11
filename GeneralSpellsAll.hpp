#ifndef GENERALSPELLSALL_HPP
#define GENERALSPELLSALL_HPP

#include "Creature.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "SpellGeneral.hpp"


class BattleCrySpell : public GeneralSpell
{
  public:
    BattleCrySpell()
      : GeneralSpell("BTLCY", "Battle Cry", 3, false)
    {
    }

    ~BattleCrySpell() override = default;

    void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override
    {
      game.printMessage("I_BTLCY");
      
      for(int i = 0; i < caster.ZONE_SIZE_; i++)
      {
        auto f_creature = caster.getFieldCreature(i);
        if(f_creature == NULL)
        {
          continue; 
        }
        f_creature->addTrait("H");
        f_creature->addTrait("T");
        f_creature->increaseAttack(3);
      }
      for(int i = 0; i < caster.ZONE_SIZE_; i++)
      {
        auto b_creature = caster.getBattleCreature(i);
        if(b_creature == NULL)
        {
          continue; 
        }
        b_creature->addTrait("H");
        b_creature->addTrait("T");
        b_creature->increaseAttack(3);
      }
    }
};

class MeteorSpell : public GeneralSpell
{
  public:
    MeteorSpell()
      : GeneralSpell("METOR", "Meteor", 4, false)
    {
    }

    ~MeteorSpell() override = default;

    void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override
    {
      game.printMessage("I_METOR");
      for(int i = 0; i < caster.ZONE_SIZE_; i++)
      {
        auto f_creature_p1 = game.getPlayer1()->getFieldCreature(i);
        auto b_creature_p1 = game.getPlayer1()->getBattleCreature(i);
        auto f_creature_p2 = game.getPlayer2()->getFieldCreature(i);
        auto b_creature_p2 = game.getPlayer2()->getBattleCreature(i);

        if(f_creature_p1)
        {
          f_creature_p1->takeDamage(3);
        }
        if(b_creature_p1)
        {
          b_creature_p1->takeDamage(3);
        }
        if(f_creature_p2)
        {
          f_creature_p2->takeDamage(3);
        }
        if(b_creature_p2)
        {
          b_creature_p2->takeDamage(3);
        }
      }
    }
};

class FireballSpell : public GeneralSpell
{
  public:
    FireballSpell()
      : GeneralSpell("FIRBL", "Fireball", 5, false)
    {
    }

    ~FireballSpell() override = default;

    void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override
    {
      game.printMessage("I_FIRBL");
      for(int i = 0; i < caster.ZONE_SIZE_; i++)
      {
        std::shared_ptr<Creature> f_creature;
        std::shared_ptr<Creature> b_creature;

        if(caster.getPlayerID() == 1)
        {
          f_creature = game.getPlayer2()->getFieldCreature(i);
          b_creature = game.getPlayer2()->getBattleCreature(i);
        }
        else
        {
          f_creature = game.getPlayer1()->getFieldCreature(i);
          b_creature = game.getPlayer1()->getBattleCreature(i);          
        }
        if(f_creature)
        {
          f_creature->takeDamage(2);
        }
        if(b_creature)
        {
          b_creature->takeDamage(2);
        }
      }
    }
};



#endif
