#ifndef HELP_COMMAND_HPP
#define HELP_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class HelpCommand : public Command
{
public:
  explicit HelpCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &player) override;
};

#endif // !HELP_COMMAND_HPP
