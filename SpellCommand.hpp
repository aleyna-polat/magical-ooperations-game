#ifndef SPELL_COMMAND_HPP
#define SPELL_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class SpellCommand : public Command
{
public:
  SpellCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &player);
  SpellType getSpellType(const std::shared_ptr<Card> &card);
};

#endif // !SPELL_COMMAND_HPP
