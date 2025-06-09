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
      : GeneralSpell("BTLCY", "Battle Cry", 3)
    {
      
    }

    ~BattleCrySpell() override = default;

    void cast(Game &game, Player &caster, std::shared_ptr<Creature>) override
    {
      game.printMessage("I_BTLCY");
      
      for(int i = 0; i < 7; i++)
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
      for(int i = 0; i < 7; i++)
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



#endif
