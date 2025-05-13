#include "Game.hpp"
#include "Config.hpp"
#include "Utils.hpp"
#include <string>

Game::Game(const Config &config)
  : config_(config)
  , game_ending_(false)
{
}

void Game::printMessage(const std::string &key) const
{
  Utils::printFormattedMessage(config_.getMessage(key), key);
}

void Game::setGameEnding(bool flag)
{
  game_ending_ = flag;
}
