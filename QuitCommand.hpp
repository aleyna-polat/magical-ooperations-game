#ifndef QUIT_COMMAND_HPP
#define QUIT_COMMAND_HPP

#include "Command.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class QuitCommand : public Command
{
public:
  explicit QuitCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &player) override;
};
#endif // !QUIT_COMMAND_HPP
