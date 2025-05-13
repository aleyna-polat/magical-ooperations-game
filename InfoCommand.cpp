#include "InfoCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <cctype>
#include <string>
#include <vector>
InfoCommand::InfoCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool InfoCommand::execute(Game &game, Player &player)
{
  (void)player;

  if (params_.size() != 1)
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }

  std::string card_id = params_[0];
  for (char &c : card_id)
  {
    c = toupper(c);
  }
  // TODO the rest
  return false;
}
