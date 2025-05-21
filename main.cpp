#include "Command.hpp"
#include "CommandParser.hpp"
#include "Config.hpp"
#include "Game.hpp"
#include "OOPException.hpp"
#include "Player.hpp"
#include "Utils.hpp"
#include <iostream>
#include <string>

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
    std::cout << std::endl;
    Config config;
    config.loadGameConfig(argv[1]);
    config.loadMessageConfig(argv[2]);
    Game game(config);
    game.runGame();
  }
  catch (const OOPException &e)
  {
    std::cout << e.what();
    return e.exit_code();
  }
  return 0;
}
