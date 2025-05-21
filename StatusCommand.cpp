#include "StatusCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <iostream>
#include <string>
#include <vector>
StatusCommand::StatusCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool StatusCommand::execute(Game &game, Player &player)
{
  (void)player;
  if (!params_.empty())
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }

  const Player *player_1 = game.getPlayer1();
  const Player *player_2 = game.getPlayer2();
  const Player *attacker = game.getAttacker();

  std::string role_p1 = (player_1 == attacker) ? "Attacker" : "Defender";
  std::string role_p2 = (player_2 == attacker) ? "Attacker" : "Defender";

  game.printMessage("D_BORDER_STATUS");

  // Player 1 Status
  std::cout << "Player 1\n"
            << "Role: " << role_p1 << "\n"
            << "Health: " << player_1->getHealth() << "\n"
            << "Mana: " << player_1->getMana() << " / " << player_1->getManaPoolSize() << "\n"
            << "Remaining Deck: " << player_1->getDeck().getDeckSize() << " card(s)\n"
            << "Graveyard Size: " << player_1->getGraveyard().getGraveyardSize() << " card(s)\n";

  game.printMessage("D_BORDER_C");

  // Player 2 Status
  std::cout << "Player 2\n"
            << "Role: " << role_p2 << "\n"
            << "Health: " << player_2->getHealth() << "\n"
            << "Mana: " << player_2->getMana() << " / " << player_2->getManaPoolSize() << "\n"
            << "Remaining Deck: " << player_2->getDeck().getDeckSize() << " card(s)\n"
            << "Graveyard Size: " << player_2->getGraveyard().getGraveyardSize() << " card(s)\n";

  game.printMessage("D_BORDER_D");
  return false;
}
