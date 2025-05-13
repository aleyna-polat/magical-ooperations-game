#ifndef GRAVEYARD_COMMAND_HPP
#define GRAVEYARD_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class GraveyardCommand : public Command
{
public:
  GraveyardCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &Player) override;
};

#endif // !GRAVEYARD_COMMAND_HPP
