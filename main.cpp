#include "Command.hpp"
#include "Config.hpp"
#include "Game.hpp"
#include "OOPException.hpp"
#include "Player.hpp"
#include <iostream>
#include <new>
#include <string>

int main(int argc, char *argv[])
{
  if (argc != 3)
  {
    std::cout << "[ERROR]\n";//Wrong number of parameters.
    return 2;
  }

  std::string game_config_path = argv[1];
  std::string message_config_path = argv[2];
  Config app_config;

  try
  {
    app_config.loadGameConfig(game_config_path);
    app_config.loadMessageConfig(message_config_path);

    Game game(app_config);
    game.runGame();
  }
  catch (const OOPException &e)
  {
    std::cout << e.what();
    return e.exit_code();
  }
  catch (const std::bad_alloc &e)
  {
    std::cout << "[ERROR]\n";// Not enough memory!
    return 1;
  }
  return 0;
}
