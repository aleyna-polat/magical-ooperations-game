#include "Game.hpp"
#include "CardMarket.hpp"
#include "Config.hpp"
#include "Utils.hpp"
#include <iostream>
#include <memory>
#include <string>
#include "Card.hpp"

Game::Game(const Config &config)
  : attacker_(nullptr)
  , defender_(nullptr)
  , current_round_(0)
  , is_game_over_(false)
  , config_(config)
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

void Game::runGame()
{
  printMessage("D_WELCOME");
  startGame();

  while (!is_game_over_)
  {
    nextRound();
    is_game_over_ = checkGameOver();
  }

  printMessage("D_BORDER_GAME_END");

  Player *winner = nullptr;

  if (attacker_->getHealth() <= 0 && defender_->getHealth() <= 0)
    printMessage("D_TIE");

  else if (attacker_->getHealth() <= 0)
  {
    printMessage("D_END_PLAYER_DEFEATED");
    winner = defender_;
  }
  else if (defender_->getHealth() <= 0)
  {
    printMessage("D_END_PLAYER_DEFEATED");
    winner = attacker_;
  }
  else if (current_round_ > config_.getMaxRounds())
  {
    printMessage("D_END_MAX_ROUNDS");
    if (attacker_->getHealth() > defender_->getHealth())
      winner = attacker_;
    else if (defender_->getHealth() > attacker_->getHealth())
      winner = defender_;
    else
      printMessage("D_TIE");
  }
  else if (attacker_->getDeck().isEmpty())
    winner = defender_;
  else if (defender_->getDeck().isEmpty())
    winner = attacker_;

  if (winner != nullptr)
  {
    if (winner == player1_.get())
    {
      std::cout << "Player 1 wins!\n";
    }
    else
    {
      std::cout << "Player 2 wins!\n";
    }
  }

  printMessage("D_END_DRAW_CARD");
}

void Game::startGame()
{
  int init_health = config_.getInitialHealth();
  int init_mana = config_.getInitialMana();
  // int max_rounds = config_.getMaxRounds();
  // int deck_size = config_.getDeckSize();

  Deck deck1, deck2;

  for (const std::string &ID : config_.getPlayer1DeckCardIDs())
  {
    deck1.addCardToBottom(CardMarket::makeCard(ID));
  }

  for (const std::string &ID : config_.getPlayer2DeckCardIDs())
  {
    deck2.addCardToBottom(CardMarket::makeCard(ID));
  }
  player1_ = std::make_unique<Player>(init_health, init_mana, deck1);
  player2_ = std::make_unique<Player>(init_health, init_mana, deck2);

  attacker_ = player1_.get();
  defender_ = player2_.get();
}

bool Game::checkGameOver()
{
  if (attacker_->getHealth() <= 0 && defender_->getHealth() <= 0)
  {
    return true;
  }
  if (attacker_->getHealth() <= 0 || defender_->getHealth() <= 0)
  {
    return true;
  }
  if (current_round_ > config_.getMaxRounds())
  {
    return true;
  }
  if (attacker_->getDeck().isEmpty() || defender_->getDeck().isEmpty())
  {
    return true;
  }
  return false;
}

void Game::nextRound()
{
  switchRoles();
  if (current_round_ % 2 == 1)
  { // odd rounds
    attacker_->refillMana();
    defender_->refillMana();
    attacker_->increaseMana(1);
    defender_->increaseMana(1);
  }

  attacker_->drawCard();
  defender_->drawCard();

  handleTurn(attacker_);
  printBoard();
  handleTurn(defender_);
  printBoard();

  startBattlePhase();
  current_round_++;
}

void Game::switchRoles()
{
  std::swap(attacker_, defender_);
}

void Game::handleTurn(Player *currentPlayer)
{
}
void Game::startBattlePhase()
{
}

int Game::getCurrentRound()
{
  return current_round_;
}
