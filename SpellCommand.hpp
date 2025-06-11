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


private:
  SpellType getSpellType(const std::shared_ptr<Card> &card);
  bool handleTargetSpell(Player& player, std::shared_ptr<Card> card, std::shared_ptr<Spell> spell, Game& game,
                         std::string target_str);
  bool handleGraveyardSpell(Player& player, std::shared_ptr<Card> card, std::shared_ptr<Spell> spell, Game& game,
                            std::string gravy_groovey_str);
  bool handleGeneralSpell(Player& player, std::shared_ptr<Card> card, std::shared_ptr<Spell> spell, Game& game);
};

#endif // !SPELL_COMMAND_HPP
