
#include "CardMarket.hpp"
#include "Creature.hpp"
#include "Spell.hpp"
#include "Traits.hpp"

//TODO
//i know this isnt an unordered map or something nicer
//wanted to get it working and see it working before i try stuff i never did
// can be changed later:)

//NOTE THE IF STATMENTS FOR THE FIRST FEW CARDS WERE DONE BY HAND
//THE REST WITH CHAT GPT!!!!!!!!!



std::unique_ptr<Card> CardMarket::makeCard(const std::string& cardId)
{

  //#############CREATURES ... WTF why so many?
  if(cardId == "AGRAT")
  {
    return std::make_unique<Creature>("AGRAT", "Angry Rat", 1, 1, 1, std::vector<std::string>{"H"});
  }
  else if(cardId == "CADET")
  {
    return std::make_unique<Creature>("CADET", "Cadet", 1, 2, 1, std::vector<std::string>{});
  }
  else if(cardId == "FARMR")
  {
    return std::make_unique<Creature>("FARMR", "Farmer", 1, 1, 2, std::vector<std::string>{"H"});
  }
  else if(cardId == "SQIRL")
  {
    return std::make_unique<Creature>("SQIRL", "Squirrel Soldier", 1, 1, 1, std::vector<std::string>{"F"});
  }
  else if(cardId == "FSHLD")
  {
    return std::make_unique<Creature>("FSHLD", "Floating Shield", 2, 0, 8, std::vector<std::string>{});
  }
  else if(cardId == "NITMR")
  {
    return std::make_unique<Creature>("NITMR", "Nightmare", 2, 5, 1, std::vector<std::string>{"H","T"});
  }
  else if(cardId == "SOLDR")
  {
    return std::make_unique<Creature>("SOLDR", "Soldier", 2, 3, 4, std::vector<std::string>{});
  }
  else if(cardId == "SNAKE")
  {
    return std::make_unique<Creature>("SNAKE", "Snake", 2, 2, 1, std::vector<std::string>{"V"});
  }
  else if(cardId == "HWOLF")
  {
    return std::make_unique<Creature>("HWOLF", "Hungry Wolf", 2, 3, 2, std::vector<std::string>{"B"});
  }
  else if(cardId == "ZOMBI")
  {
    return std::make_unique<Creature>("ZOMBI", "Zombie", 2, 2, 2, std::vector<std::string>{"U"});
  }
  else if(cardId == "ASASN")
  {
    return std::make_unique<Creature>("ASASN", "Assassin", 3, 5, 2, std::vector<std::string>{"F"});
  }
  else if(cardId == "CVLRY")
  {
    return std::make_unique<Creature>("CVLRY", "Cavalry", 3, 4, 4, std::vector<std::string>{"H"});
  }
  else if(cardId == "GLDTR")
  {
    return std::make_unique<Creature>("GLDTR", "Gladiator", 3, 5, 3, std::vector<std::string>{"C"});
  }
  else if(cardId == "KNGHT")
  {
    return std::make_unique<Creature>("KNGHT", "Knight", 3, 4, 6, std::vector<std::string>{"H"});
  }
  else if(cardId == "VAMPS")
  {
    return std::make_unique<Creature>("VAMPS", "Vampire Soldier", 3, 4, 3, std::vector<std::string>{"L"});
  }
  else if(cardId == "ALCHM")
  {
    return std::make_unique<Creature>("ALCHM", "Alchemist", 4, 4, 6, std::vector<std::string>{"V"});
  }
  else if(cardId == "TUTOR")
  {
    return std::make_unique<Creature>("TUTOR", "Evil Tutor", 4, 5, 4, std::vector<std::string>{"C","L"});
  }
  else if(cardId == "TURTL")
  {
    return std::make_unique<Creature>("TURTL", "Giant Turtle", 4, 3, 11, std::vector<std::string>{});
  }
  else if(cardId == "NINJA")
  {
    return std::make_unique<Creature>("NINJA", "Ninja", 4, 6, 4, std::vector<std::string>{"F","H"});
  }
  else if(cardId == "GUARD")
  {
    return std::make_unique<Creature>("GUARD", "Eternal Guardian", 5, 5, 5, std::vector<std::string>{"H","U"});
  }
  else if(cardId == "RAPTR")
  {
    return std::make_unique<Creature>("RAPTR", "Raptor", 5, 7, 4, std::vector<std::string>{"B","F"});
  }
  else if(cardId == "WRLCK")
  {
    return std::make_unique<Creature>("WRLCK", "Warlock", 5, 4, 7, std::vector<std::string>{"L","V"});
  }
  else if(cardId == "GOLEM")
  {
    return std::make_unique<Creature>("GOLEM", "Golem", 6, 5, 12, std::vector<std::string>{"R"});
  }
  else if(cardId == "HYDRA")
  {
    return std::make_unique<Creature>("HYDRA", "Hydra", 6, 7, 6, std::vector<std::string>{"R","U"});
  }
  else if(cardId == "KINGV")
  {
    return std::make_unique<Creature>("KINGV", "King V", 6, 6, 11, std::vector<std::string>{"C","H"});
  }
  else if(cardId == "LLICH")
  {
    return std::make_unique<Creature>("LLICH", "Likeable Lich", 7, 9, 6, std::vector<std::string>{"L","U"});
  }
  else if(cardId == "T_REX")
  {
    return std::make_unique<Creature>("T_REX", "T-Rex", 7, 13, 9, std::vector<std::string>{"B"});
  }
  else if(cardId == "VAMPL")
  {
    return std::make_unique<Creature>("VAMPL", "Vampire Lord", 7, 10, 7, std::vector<std::string>{"C","L"});
  }
  else if(cardId == "ANGEL")
  {
    return std::make_unique<Creature>("ANGEL", "Angel", 8, 9, 14, std::vector<std::string>{"H"});
  }
  else if(cardId == "DRAGN")
  {
    return std::make_unique<Creature>("DRAGN", "Dragon", 8, 13, 10, std::vector<std::string>{"B","C"});
  }
  else if(cardId == "SLAYR")
  {
    return std::make_unique<Creature>("SLAYR", "Slayer", 8, 15, 6, std::vector<std::string>{"F","H"});
  }
  else if(cardId == "D_GOD")
  {
    return std::make_unique<Creature>("D_GOD", "Demi-God", 9, 15, 15, std::vector<std::string>{"R","U"});
  }
  else if(cardId == "DEVIL")
  {
    return std::make_unique<Creature>("DEVIL", "Devil", 9, 16, 7, std::vector<std::string>{"B","F"});
  }

  //######################SPELLS #### WTF
  else if(cardId == "BTLCY")
  {
    return std::make_unique<Spell>("BTLCY", "Battle Cry", 3, SpellType::GENERAL);
  }
  else if(cardId == "METOR")
  {
    return std::make_unique<Spell>("METOR", "Meteor", 4, SpellType::GENERAL);
  }
  else if(cardId == "FIRBL")
  {
    return std::make_unique<Spell>("FIRBL", "Fireball", 5, SpellType::GENERAL);
  }
  else if(cardId == "CLONE")
  {
    return std::make_unique<Spell>("CLONE", "Clone", -1, SpellType::TARGET, true);
  }
  else if(cardId == "CURSE")
  {
    return std::make_unique<Spell>("CURSE", "Death Curse", -1, SpellType::TARGET, true);
  }
  else if(cardId == "SHOCK")
  {
    return std::make_unique<Spell>("SHOCK", "Shock", 1, SpellType::TARGET);
  }
  else if(cardId == "MOBLZ")
  {
    return std::make_unique<Spell>("MOBLZ", "Mobilize", 2, SpellType::TARGET);
  }
  else if(cardId == "RRUSH")
  {
    return std::make_unique<Spell>("RRUSH", "Rapid Rush", 2, SpellType::TARGET);
  }
  else if(cardId == "SHILD")
  {
    return std::make_unique<Spell>("SHILD", "Shield", 2, SpellType::TARGET);
  }
  else if(cardId == "AMPUT")
  {
    return std::make_unique<Spell>("AMPUT", "Amputate", 3, SpellType::TARGET);
  }
  else if(cardId == "FINAL")
  {
    return std::make_unique<Spell>("FINAL", "Final Act", 3, SpellType::TARGET);
  }
  else if(cardId == "LYLTY")
  {
    return std::make_unique<Spell>("LYLTY", "Loyalty", 3, SpellType::TARGET);
  }
  else if(cardId == "ZMBFY")
  {
    return std::make_unique<Spell>("ZMBFY", "Zombify", 4, SpellType::TARGET);
  }
  else if(cardId == "BLOOD")
  {
    return std::make_unique<Spell>("BLOOD", "Bloodlust", 5, SpellType::TARGET);
  }
  else if(cardId == "MEMRY")
  {
    return std::make_unique<Spell>("MEMRY", "Heroic Memory", -1, SpellType::GRAVEYARD, true);
  }
  else if(cardId == "REVIV")
  {
    return std::make_unique<Spell>("REVIV", "Revive", 2, SpellType::GRAVEYARD);
  }

  //############# TODO some THROW ERR BUT NOT SURE IF POSSIBLE SINCE MAGIC NUMBER
  else
  {
    printf("TODO CARD NOT FOUND \n");
    exit(1);
  }
}
