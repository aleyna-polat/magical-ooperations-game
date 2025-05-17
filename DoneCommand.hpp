#ifndef DONE_COMMAND_HPP
#define DONE_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class DoneCommand : public Command
{
public:
  explicit DoneCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &player) override;
};

#endif // !DONE_COMMAND_HPP
