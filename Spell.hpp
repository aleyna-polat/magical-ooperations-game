#ifndef SPELL_HPP
#define SPELL_HPP

#include "Card.hpp"
#include <string>
#include <vector>

enum class SpellType
{
  GENERAL,
  TARGET,
  GRAVEYARD
};

class Spell : public Card
{
private:
  SpellType type_;

public:
};

#endif