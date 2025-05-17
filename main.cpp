#include "Command.hpp"
#include "CommandParser.hpp"
#include "Config.hpp"
#include "OOPException.hpp"
#include "Player.hpp"
#include "Utils.hpp"
#include <iostream>
#include <string>
#include "Game.hpp"

int main(int argc, char *argv[])
{
  if (argc != 3)
  {
    std::cout << "[ERROR] Wrong number of parameters.\n";
    return 2;
  }

  std::string gameConfigPath = argv[1];
  std::string messageConfigPath = argv[2];
  Config app_config;

  try
  {

    app_config.loadGameConfig(gameConfigPath);
    app_config.loadMessageConfig(messageConfigPath);

    Utils::printFormattedMessage(app_config.getMessage("D_BORDER_D"), "D_BORDER_D");
    Utils::printFormattedMessage(app_config.getMessage("D_WELCOME"), "D_WELCOME");
    Utils::printFormattedMessage(app_config.getMessage("D_BORDER_D"), "D_BORDER_D");
    Config config;
    config.loadGameConfig(argv[1]);
    config.loadMessageConfig(argv[2]);
    Game game(config);
    game.printBoard();
    std::cout << '\n';
    game.runGame();

#define TEST
#ifdef TEST
    // --- Test printing for loaded configurations ---
    std::cout << "\n--- Configuration Test Print ---\n";
    std::cout << "Initial Player Health: " << app_config.getInitialHealth() << std::endl;
    std::cout << "Max Rounds: " << app_config.getMaxRounds() << std::endl;
    std::cout << "Deck Size (from config): " << app_config.getDeckSize() << std::endl;
    std::cout << "Initial Mana: " << app_config.getInitialMana() << std::endl;

    // Print Player 1's Deck
    const std::vector<std::string> &p1Deck = app_config.getPlayer1DeckCardIDs();
    std::cout << "Player 1 Deck (" << p1Deck.size() << " cards): ";
    for (size_t i = 0; i < p1Deck.size(); ++i)
    {
      std::cout << p1Deck[i] << (i == p1Deck.size() - 1 ? "" : "; ");
    }
    std::cout << std::endl;

    // Print Player 2's Deck
    const std::vector<std::string> &p2Deck = app_config.getPlayer2DeckCardIDs();
    std::cout << "Player 2 Deck (" << p2Deck.size() << " cards): ";
    for (size_t i = 0; i < p2Deck.size(); ++i)
    {
      std::cout << p2Deck[i] << (i == p2Deck.size() - 1 ? "" : "; ");
    }
    std::cout << std::endl;
    std::cout << "--- End Configuration Test Print ---\n\n";

    Utils::printFormattedMessage(app_config.getMessage("E_UNKNOWN_COMMAND"), "E_UNKNOWN_COMMAND");
    Utils::printFormattedMessage(app_config.getMessage("I_CLONE"), "I_CLONE");

#endif // TEST
  }
  catch (const OOPException &e)
  {
    std::cout << e.what();
    return e.exit_code();
  }
  return 0;
}
