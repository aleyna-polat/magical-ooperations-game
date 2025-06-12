//---------------------------------------------------------------------------------------------------------------------
//
// Starting point of our program
// expects exactly two params in argv
// mainly used to catch and forward different errors/error codes
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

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
  //we need exactly two args otherwise error
  if (argc != 3)
  {
    std::cout << "[ERROR] Wrong number of parameters.\n";
    return 2;
  }

  //transfer game and message config paths to strings and make a config object to hold config values (still empty)
  std::string game_config_path = argv[1];
  std::string message_config_path = argv[2];
  Config app_config;

  try
  {
    //tries to load config, alos mainly used to catch and prevent faults by looking at file and magic
    //these can also throw errors if we are missing magic etc
    app_config.loadGameConfig(game_config_path);
    app_config.loadMessageConfig(message_config_path);

    //we create a game instance from the config we just loaded successfully and start the main game loop
    Game game(app_config);
    game.runGame();
  }
  catch (const OOPException &e)
  {
    //catches exeptions such as invalid config files
    std::cout << e.what(); //prints error message
    return e.exit_code();  //returns appropriate error value
  }
  catch (const std::bad_alloc &e)
  {
    //memory could be allocated/alloc failure
    std::cout << "[ERROR] Not enough memory!\n";
    return 1;
  }
  //SUCCESS!:)
  return 0;
}
