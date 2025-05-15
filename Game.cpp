#include "Game.hpp"
#include "Config.hpp"
#include "Utils.hpp"
#include <iostream>
#include <string>
#include "Card.hpp"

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
  
  if(!print_board_)
  {
    return;
  }

  //int defender = getDefender(); //dont think youll need round as that might be subject to change
  //int attacker = getAttacker(); //with cards for exmaple or something
  int defender = 0;//placeholder
  int attacker = 1;//todo remove these

  printDefenderBorder(defender);
  printFieldZone(defender);
  printBorderA();
  printBattleZone(defender);
  printBorderB();
  printBattleZone(attacker);
  printBorderA();
  printFieldZone(attacker);
  printAttackerBorder(attacker);
}

void Game::printDefenderBorder(int player_id)
{
  printf("================================== DEFENDER: PLAYER %d ===================================\n", player_id);
}

void Game::printAttackerBorder(int player_id)
{
  printf("================================== ATTACKER: PLAYER %d ===================================\n", player_id);
}

void Game::printFieldZone(int player_id)
{
  for(int line = 0; line < 4; line++)
  {
    printf("F   ");  
    for(int slot = 0; slot < 7; slot++)
    {
      printCardInSlot(slot, player_id, line);
      printf("   ");
    }
    printf("F\n");
  }
}

void Game::printCardInSlot(int slot, int player_id, int line)
{
  /*
  Card* card = board_.getFieldZoneCreature(player_id, slot);
  if(card != NULL)
  {
    card->printCardAtLine(line);
  }
  else*/
  {
    printf("         ");
  }
}

void Game::printBattleZone(int player_id)
{
  for(int line = 0; line < 4; line++)
  {
    printf("B   ");
    for (int slot = 0; slot < 7; slot++)
    {
      printBattleCardInSlot(slot, player_id, line);
      printf("   ");
    }
    printf("B\n");
  }
}

void Game::printBattleCardInSlot(int slot, int player_id, int line)
{
  /*
  Card* card = board_.getBattleCreature(player_id, slot);
  if(card != NULL)
  {
    card->printCardAtLine(line);
  }
  else*/
  {
    std::printf("         ");
  }
}

void Game::printBorderA(void)
{
  printf("===[---------]=[---------]=[---------]=[---------]=[---------]=[---------]=[---------]===\n");
}

void Game::printBorderB()
{
  printf("~~~[~~~ 1 ~~~]~[~~~ 2 ~~~]~[~~~ 3 ~~~]~[~~~ 4 ~~~]~[~~~ 5 ~~~]~[~~~ 6 ~~~]~[~~~ 7 ~~~]~~~\n");
}
