#ifndef BOARD_COMMAND_HPP
#define BOARD_COMMAND_HPP

#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
class BoardCommand : public Command
{
public:
  explicit BoardCommand(const std::vector<std::string> &params);
  bool execute(Game &game, Player &player) override;
};

#endif // !BOARD_COMMAND_HPP
