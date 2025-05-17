#include "DoneCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <string>
#include <vector>
DoneCommand::DoneCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool DoneCommand::execute(Game &game, Player &player)
{
  if (!params_.empty())
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }

  player.handleEndOfTurnTraits(game);
  if (game.getPrintBoardActive())
  {
    game.printBoard();
  }
  // Next, if the command was executed by the Attacker, the Defender starts their turn in the Setup Phase and is
  // prompted for input. If the command was executed by the Defender, the Setup Phase ends and the Battle Phase starts.
  return true;
}
