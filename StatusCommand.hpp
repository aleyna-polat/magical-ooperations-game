#ifndef STATUS_COMMAND_HPP
#define STATUS_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class StatusCommand : public Command
{
public:
  explicit StatusCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &player) override;
};

#endif // !STATUS_COMMAND_HPP
