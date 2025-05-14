#include "Game.hpp"
#include "Config.hpp"
#include "Utils.hpp"
#include <iostream>
#include <string>

Game::Game(const Config &config)
  : config_(config)
  , game_ending_(false)
  , print_board_(true)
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

void Game::togglePrintBoard()
{
  print_board_ = !print_board_;
  if (print_board_)
  {
    printBoard();
  }
}

void Game::printBoard()
{
  // TODO print the board
  std::cout << "here should be the printed board" << std::endl;
}
