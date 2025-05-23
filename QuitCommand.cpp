#include "QuitCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>

QuitCommand::QuitCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool QuitCommand::execute(Game &game, Player &player)
{
  (void)player;
  if (!params_.empty())
  {
    game.printMessage("E_UNKNOWN_COMMAND");
    return false;
  }
  game.setGameEnding(true);
  game.setGameQuit();
  return true;
}
