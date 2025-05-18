#include "Game.hpp"
#include "Card.hpp"
#include "CardMarket.hpp"
#include "Command.hpp"
#include "CommandParser.hpp"
#include "Config.hpp"
#include "Utils.hpp"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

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

  if (!print_board_)
  {
    return;
  }

  // int defender = getDefender(); //dont think youll need round as that might be subject to change
  // int attacker = getAttacker(); //with cards for exmaple or something
  int defender = 0; // placeholder
  int attacker = 1; // todo remove these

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
  for (int line = 0; line < 4; line++)
  {
    printf("F   ");
    for (int slot = 0; slot < 7; slot++)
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
  for (int line = 0; line < 4; line++)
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
  player1_ = std::make_unique<Player>(init_health, init_mana, std::move(deck1));
  player2_ = std::make_unique<Player>(init_health, init_mana, std::move(deck2));

  attacker_ = player1_.get();
  defender_ = player2_.get();
}

bool Game::checkGameOver()
{
  if (attacker_->getHealth() <= 0 && defender_->getHealth() <= 0)
  {
    setGameEnding(true);
    return true;
  }
  if (attacker_->getHealth() <= 0 || defender_->getHealth() <= 0)
  {
    setGameEnding(true);
    return true;
  }
  if (current_round_ > config_.getMaxRounds())
  {
    setGameEnding(true);
    return true;
  }
  if (attacker_->getDeck().isEmpty() || defender_->getDeck().isEmpty())
  {
    setGameEnding(true);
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
  std::string input;

  while (!game_ending_)
  {
    std::cout << "\nP";
    if (currentPlayer == player1_.get())
      std::cout << "1";
    else
      std::cout << "2";
    std::cout << ">";
    if (!std::getline(std::cin, input))
    {
      setGameEnding(true);
      break;
    }

    Command_ptr command = CommandParser::parse(input);

    if (!command)
    {
      printMessage("E_UNKNOWN_COMMAND");
      continue;
    }

    if (command->execute(*this, *currentPlayer) || game_ending_)
      break;
  }
}
void Game::startBattlePhase()
{
  printMessage("D_BORDER_BATTLE_PHASE");
  for (int slot = 0; slot < 7; ++slot)
  {
    std::cout << "---------------------------------------- SLOT" << slot + 1
              << "-----------------------------------------\n";

    Creature *attackersCard = attacker_->getBattleCreature(slot);
    if (!attackersCard)
      continue;

    Creature *defendersCard = defender_->getBattleCreature(slot);

    // if there is no defender at the same slot
    if (!defendersCard)
    {
      printMessage("I_DIRECT");
      defender_->takeDamage(attackersCard->getCurrentAttack());
      if (checkGameOver())
        return;
      continue;
    }

    // Fight between two creatures
    printMessage("I_FIGHT");

    // first strike trait control
    bool attackerFS = attackersCard->hasTrait("F");
    bool defenderFS = defendersCard->hasTrait("F");

    if (defenderFS && !attackerFS)
    {
      printMessage("D_ATTACK_1");
      printMessage("I_FIRST_STRIKE");
      resolveAttack(defendersCard, attackersCard);
      if (attackersCard->getCurrentHealth() <= 0)
      {
        deadCreature(attacker_, slot);
        if (checkGameOver())
          return;
        continue;
      }
      printMessage("D_ATTACK_2");
      resolveAttack(attackersCard, defendersCard);
    }
    else if (attackerFS && !defenderFS)
    {
      printMessage("D_ATTACK_1");
      printMessage("I_FIRST_STRIKE");
      resolveAttack(attackersCard, defendersCard);
      if (defendersCard->getCurrentHealth() <= 0)
      {
        deadCreature(defender_, slot);
        if (checkGameOver())
          return;
        continue;
      }
      printMessage("D_ATTACK_2");
      resolveAttack(defendersCard, attackersCard);
    }
    else
    {
      printMessage("D_ATTACK_1");
      resolveAttack(attackersCard, defendersCard);
      printMessage("D_ATTACK_2");
      resolveAttack(defendersCard, attackersCard);
    }

    // cleanup
    if (attackersCard->getCurrentHealth() <= 0)
    {
      deadCreature(attacker_, slot);
    }
    if (defendersCard->getCurrentHealth() <= 0)
    {
      deadCreature(defender_, slot);
    }

    if (checkGameOver())
      return;
  }

  printMessage("D_BORDER_BATTLE_END");

  removeTemporaryCreatures(attacker_);
  removeTemporaryCreatures(defender_);

  attacker_->returnCreaturesToField();
  defender_->returnCreaturesToField();

  reviveUndying(attacker_);
  reviveUndying(defender_);
}

void Game::resolveAttack(Creature *attacker, Creature *defender)
{
  int damage = attacker->getCurrentAttack();
  defender->takeDamage(damage);

  if (attacker->hasTrait("B"))
  {
    int excess = damage - defender->getCurrentHealth();
    if (excess < 0)
      excess = 0;
    printMessage("I_BRUTAL");
    Player *playerDefender = nullptr;
    if (defender == attacker_->getBattleZone()[0])
      playerDefender = defender_;
    else
      playerDefender = attacker_;
    playerDefender->takeDamage(excess);
  }

  if (attacker->hasTrait("L"))
  {
    attacker->heal(2);
    printMessage("I_LIFESTEAL");
  }

  if (attacker->hasTrait("V"))
  {
    defender->addTrait("P");
  }
}

void Game::deadCreature(Player *player, int slot)
{
  Creature *dead = player->getBattleZone()[slot];
  if (dead)
  {
    player->addToGraveyard(std::unique_ptr<Creature>(dead));
    player->getBattleZone()[slot] = nullptr;
  }
}

void Game::removeTemporaryCreatures(Player *player)
{
  auto &field = player->getFieldZone();
  auto &battle = player->getBattleZone();

  for (int i = 0; i < 7; ++i)
  {
    if (field[i] && field[i]->hasTrait("T"))
    {
      printMessage("I_TEMPORARY");
      player->addToGraveyard(std::unique_ptr<Creature>(field[i]));
      field[i] = nullptr;
    }
    if (battle[i] && battle[i]->hasTrait("T"))
    {
      printMessage("I_TEMPORARY");
      player->addToGraveyard(std::unique_ptr<Creature>(battle[i]));
      battle[i] = nullptr;
    }
  }
}

void Game::reviveUndying(Player *player)
{
  auto &graveyard = player->getGraveyard().getCreaturesInGraveyard();
  auto &field = player->getFieldZone();
  std::vector<Creature *> toRevive;

  for (auto i = graveyard.rbegin(); i != graveyard.rend(); ++i)
  {
    Creature *c = i->get();
    if (c->hasTrait("U"))
    {
      toRevive.push_back(c);
    }
  }

  for (Creature *creature : toRevive)
  {
    bool placed = false;
    for (int i = 0; i < 7; ++i)
    {
      if (!field[i])
      {
        creature->resetToBase();
        creature->removeTrait("U");
        field[i] = creature;
        printMessage("I_UNDYING");
        placed = true;
        break;
      }
    }
  }
}

int Game::getCurrentRound()
{
  return current_round_;
}

/*
DONE B   Brutal        Battle
DONE F   First Strike  Battle
DONE L   Life Steal    Battle
DONE V   Venomous      Battle
R   Regenerate    End of Turn
P   Poisoned      End of Turn
DONE U   Undying       End of Battle Phase
DONE T   Temporary     End of Battle Phase
C   Challenger    Moved into Battle Zone
H   Haste         Moved into Battle Zone
*/

bool Game::getPrintBoardActive() const
{
  return print_board_;
}

const Config &Game::getConfig() const
{
  return config_;
}

int Game::getRoundNumber() const
{
  return current_round_;
}

const Player *Game::getPlayer1() const
{
  return player1_.get();
}
const Player *Game::getPlayer2() const
{
  return player2_.get();
}
const Player *Game::getAttacker() const
{
  return attacker_;
}
const Player *Game::getDefender() const
{
  return defender_;
}

//non const for spells etc
Player* Game::getPlayer1()
{
  return player1_.get();
}
Player* Game::getPlayer2()
{
  return player2_.get();
}
Player* Game::getAttacker()
{
  return attacker_;
}
Player* Game::getDefender()
{
  return defender_;
}
