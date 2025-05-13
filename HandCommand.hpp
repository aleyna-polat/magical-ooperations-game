#ifndef HAND_COMMAND_HPP
#define HAND_COMMAND_HPP

#include "Command.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class HandCommand : public Command
{
public:
  explicit HandCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &player) override;
};

#endif // !HAND_COMMAND_HPP
