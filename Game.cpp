#include "Game.hpp"
#include "CardMarket.hpp"
#include "Command.hpp"
#include "CommandParser.hpp"
#include "Config.hpp"
#include "Player.hpp"
#include <fstream>
#include <iostream>
#include <memory>
#include <string>

Game::Game(const Config &config)
  : attacker_(nullptr)
  , defender_(nullptr)
  , current_round_(0)
  , config_(config)
  , game_ending_(false)
  , print_board_(true)

{
  int init_health = config_.getInitialHealth();
  int init_mana = config_.getInitialMana();
  // int max_rounds = config_.getMaxRounds();
  // int deck_size = config_.getDeckSize();

  Deck deck1, deck2;

  for (const std::string &id : config.getPlayer1DeckCardIDs())
  {
    auto card = CardMarket::makeCard(id);
    if (card)
    {
      deck1.addCardToBottom(std::move(card));
    }
  }

  for (const std::string &ID : config_.getPlayer2DeckCardIDs())
  {
    deck2.addCardToBottom(CardMarket::makeCard(ID));
  }
  player1_ = std::make_unique<Player>(1, init_health, init_mana, std::move(deck1));
  player2_ = std::make_unique<Player>(2, init_health, init_mana, std::move(deck2));

  attacker_ = player1_.get();
  defender_ = player2_.get();
  printMessage("D_BORDER_D");
  printMessage("D_WELCOME");
  printMessage("D_BORDER_D");

  std::cout << std::endl;
}

void Game::printMessage(const std::string &key) const
{
  char type_abbreviation;
  std::string printin_prefix = "";
  if (key.empty())
  {
    // TODO exception
  }
  type_abbreviation = key[0];

  if (type_abbreviation == 'E')
  {
    printin_prefix = "[ERROR] ";
  }
  else if (type_abbreviation == 'I')
  {
    printin_prefix = "[INFO] ";
  }
  else
  {
    // descriptions dont have a printing prefix
  }

  std::cout << printin_prefix << config_.getMessage(key) << std::endl;
}

void Game::setGameEnding(bool flag)
{
  game_ending_ = flag;
}

void Game::setGameQuit()
{
  quit_req_by_user_ = true;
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
  if (!print_board_)
  {
    return;
  }
  std::cout << "================================== DEFENDER: PLAYER " << defender_->getPlayerID()
            << " ===================================" << std::endl;
  printFieldZone(defender_);
  printMessage("D_BORDER_A");
  printBattleZone(defender_);
  printMessage("D_BORDER_B");
  printBattleZone(attacker_);
  printMessage("D_BORDER_A");
  printFieldZone(attacker_);
  std::cout << "================================== ATTACKER: PLAYER " << attacker_->getPlayerID()
            << " ===================================" << std::endl;
}

void Game::printFieldZone(Player *player)
{
  for (int line = 0; line < 4; line++)
  {
    std::cout << "F   ";
    for (int slot = 0; slot < 7; slot++)
    {
      if (player->getFieldCreature(slot))
      {
        player->getFieldCreature(slot)->printCreatureAtLine(line);
      }
      else
      {
        std::cout << "         ";
      }
      std::cout << "   ";
    }
    std::cout << "F" << std::endl;
  }
}

void Game::printBattleZone(Player *player)
{
  for (int line = 0; line < 4; line++)
  {
    std::cout << "B   ";
    for (int slot = 0; slot < 7; slot++)
    {
      if (player->getBattleCreature(slot))
      {
        player->getBattleCreature(slot)->printCreatureAtLine(line);
      }
      else
      {
        std::cout << "         ";
      }
      std::cout << "   ";
    }
    std::cout << "B" << std::endl;
  }
}

void Game::runGame()
{
  attacker_ = player1_.get();
  defender_ = player2_.get();

  for (int i = 0; i < 6; i++)
  {
    attacker_->drawCard();
    defender_->drawCard();
  }

  while (!game_ending_)
  {
    nextRound();
    if (quit_req_by_user_)
    {
      return;
    }
    game_ending_ = checkGameOver();
  }

  printf("\n");
  printMessage("D_BORDER_GAME_END");

  Player *winner = nullptr;

  if (attacker_->getHealth() <= 0 && defender_->getHealth() <= 0)
  {
    printMessage("D_END_PLAYER_DEFEATED");
    winner = nullptr;
  }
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
  else if (attacker_->getDeck().isEmpty() || defender_->getDeck().isEmpty())
  {
    printMessage("D_END_DRAW_CARD");
    if (attacker_->getDeck().isEmpty())
    {
      winner = defender_;
    }
    else if (defender_->getDeck().isEmpty())
    {
      winner = attacker_;
    }
  }
  else if (current_round_ > config_.getMaxRounds())
  {
    printMessage("D_END_MAX_ROUNDS");

    if (attacker_->getHealth() > defender_->getHealth())
    {
      winner = attacker_;
    }
    else if (defender_->getHealth() > attacker_->getHealth())
    {
      winner = defender_;
    }
    else
    {
      winner = nullptr;
    }
  }

  std::string result_line;
  if (winner == nullptr)
  {
    printMessage("D_TIE");
    result_line = "It's a tie...\n";
  }
  else
  {
    if (winner == player1_.get())
    {
      result_line = "Player 1 has won! Congratulations!\n";
      std::cout << result_line;
    }
    else
    {
      result_line = "Player 2 has won! Congratulations!\n";
      std::cout << result_line;
    }
    printMessage("D_BORDER_D");
  }

  std::fstream file(config_.getGameConfigFilePath(), std::ios::in | std::ios::out | std::ios::app);

  if (!file.is_open())
  {
    printMessage("I_FILE_WRITE_FAILED");
  }
  else
  {
    file << "\n" << result_line;
    file.close();
  }
}

bool Game::checkGameOver()
{
  if (game_ending_ == true) // this isnt a nice solution but game ending is used weirdly
  {
    return true;
  }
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
  // if (attacker_->getDeck().isEmpty() || defender_->getDeck().isEmpty())
  //{
  //   setGameEnding(true);
  //   return true;
  // }
  return false;
}

void Game::nextRound()
{
  current_round_++;
  checkGameOver();

  if (current_round_ % 2 != 0)
  {
    // attacker_ = player1_.get();
    // defender_ = player2_.get();
    player1_->increaseManaPool(1);
    player2_->increaseManaPool(1);
    // player1_->refillMana(); allready done by increasemanapool
    // player2_->refillMana();
  }

  if (current_round_ % 4 == 1 || current_round_ % 4 == 0)
  {
    attacker_ = player1_.get();
    defender_ = player2_.get();
  }
  else
  {
    attacker_ = player2_.get();
    defender_ = player1_.get();
  }

  printMessage("D_BORDER_D");
  std::cout << "                                         ROUND " << current_round_ << std::endl;
  printMessage("D_BORDER_D");

  if (print_board_)
  {
    printBoard();
  }

  if (!attacker_->drawCard())
  {
    setGameEnding(true);
    return;
  }
  if (!defender_->drawCard())
  {
    setGameEnding(true);
    return;
  }

  checkGameOver();

  if (!game_ending_)
  {
    handleTurn(attacker_);
    if (print_board_ && !game_ending_)
    {
      printBoard();
    }
  }

  if (!game_ending_)
  {
    handleTurn(defender_);
    if (print_board_ && !game_ending_)
    {
      printBoard();
    }
  }

  if (!game_ending_)
  {
    startBattlePhase();
  }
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
    {
      std::cout << "1";
    }
    else
    {
      std::cout << "2";
    }
    std::cout << "> ";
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

    bool finished = (command->execute(*this, *currentPlayer) || game_ending_);

    getRidOfDeadCreatures();

    if (finished)
    {
      break;
    }
  }
}
void Game::startBattlePhase()
{
  std::cout << std::endl;
  printMessage("D_BORDER_BATTLE_PHASE");
  for (int slot = 0; slot < 7; ++slot)
  {
    std::cout << "---------------------------------------- SLOT " << slot + 1 << " "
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
  std::cout << std::endl;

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
  int defender_health_before = defender->getCurrentHealth();
  defender->takeDamage(damage);

  if (attacker->hasTrait("B"))
  {
    int excess = damage - defender_health_before;
    if (excess >= 0)
    {
      printMessage("I_BRUTAL");

      Player *defenderOwner = defender_;

      for (Creature *c : defender_->getBattleZone())
      {
        if (attacker == c)
        {
          defenderOwner = attacker_;
          break;
        }
      }
      defenderOwner->takeDamage(excess);
    }
  }

  if (attacker->hasTrait("L"))
  {
    attacker->heal(2);
    printMessage("I_LIFESTEAL");
  }

  if (attacker->hasTrait("V"))
  {
    defender->addTrait("P");
    printMessage("I_VENOMOUS");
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

int Game::getCurrentRound() const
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
DONE C   Challenger    Moved into Battle Zone
DONE H   Haste         Moved into Battle Zone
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

// non const for spells etc
Player *Game::getPlayer1()
{
  return player1_.get();
}
Player *Game::getPlayer2()
{
  return player2_.get();
}
Player *Game::getAttacker()
{
  return attacker_;
}
Player *Game::getDefender()
{
  return defender_;
}

// ideally this would be called when a creature takes damage
// can also be used to remove cretaure from field if they die due to effects and other stuf
// just set heapth to 0 and call
// make surer to print beforehand probabyl
void Game::getRidOfDeadCreatures()
{
  // this sint the nicest way to do this i think but it gets the job done
  Player *player = player1_.get();

  for (int i = 0; i < 7; i++)
  {
    Creature *creature_f = player->getFieldCreature(i);
    if (creature_f != NULL && creature_f->getCurrentHealth() < 1)
    {
      remCreature(player, creature_f, i, true);
    }
    Creature *creature_b = player->getBattleCreature(i);
    if (creature_b != NULL && creature_b->getCurrentHealth() < 1)
    {
      remCreature(player, creature_b, i, true);
    }
  }

  Player *player2 = player2_.get();
  for (int i = 0; i < 7; i++)
  {
    Creature *creature_f = player->getFieldCreature(i);
    if (creature_f != NULL && creature_f->getCurrentHealth() < 1)
    {
      remCreature(player, creature_f, i, true);
    }
    Creature *creature_b = player->getBattleCreature(i);
    if (creature_b != NULL && creature_b->getCurrentHealth() < 1)
    {
      remCreature(player, creature_b, i, true);
    }
  }
}

// removes creature from given zone, player needs to be the player the card belongs to so watch out for that
// in doubt maybe call twice once for each player or be smart about it in the first place
void Game::remCreature(Player *player, Creature *creature, int slot, bool isFieldZone)
{
  if (creature != NULL && creature->getCurrentHealth() < 1)
  {
    std::vector<std::unique_ptr<Card>> &cards_on_board = player->getCardsOnBoard();

    for (int i = 0; i < cards_on_board.size(); i++)
    {
      if (cards_on_board[i].get() == creature)
      {
        std::unique_ptr<Card> dead_creature_card = std::move(cards_on_board[i]);
        cards_on_board.erase(cards_on_board.begin() + i);

        // i feel like workig with unique ptrs really isnt as grat as we are told WTF
        // this took a while lol
        Creature *dead_creature = static_cast<Creature *>(dead_creature_card.get());
        std::unique_ptr<Creature> dead_creature_unique(dead_creature);
        player->addToGraveyard(std::move(dead_creature_unique)); // because there can only be one owner

        if (isFieldZone)
        {
          player->removeFieldCreature(slot);
        }
        else
        {
          player->removeBattleCreature(slot);
        }
      }
    }
  }
}