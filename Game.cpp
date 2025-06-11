#include "Game.hpp"
#include "CardMarket.hpp"
#include "Command.hpp"
#include "CommandParser.hpp"
#include "Config.hpp"
#include "Player.hpp"
#include <algorithm>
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
  , quit_req_by_user_(false)
  , empty_deck_by_(EmptyDeckBy::None)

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
      deck1.addCardToBottom(card);
    }
  }

  for (const std::string &ID : config_.getPlayer2DeckCardIDs())
  {
    deck2.addCardToBottom(CardMarket::makeCard(ID));
  }
  player1_ = std::make_shared<Player>(1, init_health, init_mana, std::move(deck1));
  player2_ = std::make_shared<Player>(2, init_health, init_mana, std::move(deck2));

  attacker_ = player1_;
  defender_ = player2_;
  printMessage("D_BORDER_D");
  printMessage("D_WELCOME");
  printMessage("D_BORDER_D");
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

void Game::printFieldZone(std::shared_ptr<Player> player)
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

void Game::printBattleZone(std::shared_ptr<Player> player)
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

void Game::handleGameEnding()
{
  std::cout << std::endl;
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
    winner = defender_.get();
  }
  else if (defender_->getHealth() <= 0)
  {
    printMessage("D_END_PLAYER_DEFEATED");
    winner = attacker_.get();
  }
  else if (empty_deck_by_ == EmptyDeckBy::Attacker)
  {
    printMessage("D_END_DRAW_CARD");
    winner = defender_.get();
  }
  else if (empty_deck_by_ == EmptyDeckBy::Defender)
  {
    printMessage("D_END_DRAW_CARD");
    winner = attacker_.get();
  }

  else if (current_round_ > config_.getMaxRounds())
  {
    printMessage("D_END_MAX_ROUNDS");

    if (attacker_->getHealth() > defender_->getHealth())
    {
      winner = attacker_.get();
    }
    else if (defender_->getHealth() > attacker_->getHealth())
    {
      winner = defender_.get();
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
    printMessage("D_BORDER_D");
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

void Game::runGame()
{
  constexpr int N_STARTING_CARDS = 6;
  attacker_ = player1_;
  defender_ = player2_;

  for (int i = 0; i < N_STARTING_CARDS; i++)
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
  handleGameEnding();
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
  if (game_ending_)
  {
    return;
  }

  if (current_round_ % 2 != 0)
  {
    player1_->increaseManaPool(1);
    player2_->increaseManaPool(1);
  }

  if (current_round_ % 4 == 1 || current_round_ % 4 == 0)
  {
    attacker_ = player1_;
    defender_ = player2_;
  }
  else
  {
    attacker_ = player2_;
    defender_ = player1_;
  }

  std::cout << std::endl;
  printMessage("D_BORDER_D");
  std::cout << "                                         ROUND " << current_round_ << std::endl;
  printMessage("D_BORDER_D");

  if (print_board_)
  {
    printBoard();
  }

  if (!attacker_->drawCard())
  {
    empty_deck_by_ = EmptyDeckBy::Attacker;
    setGameEnding(true);
    return;
  }
  if (!defender_->drawCard())
  {
    empty_deck_by_ = EmptyDeckBy::Defender;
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

void Game::handleTurn(std::shared_ptr<Player> current_player)
{
  std::string input;

  while (!game_ending_)
  {
    std::cout << "\nP";
    if (current_player == player1_)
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

    bool finished = (command->execute(*this, *current_player) || game_ending_);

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

    auto attackersCard = attacker_->getBattleCreature(slot);
    if (!attackersCard)
    {
      continue;
    }

    auto defendersCard = defender_->getBattleCreature(slot);

    // if there is no defender at the same slot
    if (!defendersCard)
    {
      printMessage("I_DIRECT");
      defender_->takeDamage(attackersCard->getCurrentAttack());
      if (checkGameOver())
      {
        return;
      }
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
        {
          return;
        }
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
        {
          return;
        }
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
    {
      return;
    }
  }

  printMessage("D_BORDER_BATTLE_END");

  removeTemporaryCreatures(attacker_);
  removeTemporaryCreatures(defender_);

  attacker_->returnCreaturesToField();
  defender_->returnCreaturesToField();

  reviveUndying(attacker_);
  reviveUndying(defender_);
}

void Game::resolveAttack(std::shared_ptr<Creature> attacker, std::shared_ptr<Creature> defender)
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

      auto defenderOwner = defender_;

      for (std::shared_ptr<Creature> c : defender_->getBattleZone())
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

void Game::deadCreature(std::shared_ptr<Player> player, int slot)
{
  auto dead_creature = player->getBattleCreature(slot);
  if (!dead_creature)
  {
    return;
  }

  player->addToGraveyard(dead_creature);
  player->removeBattleCreature(slot);

  auto &cards_on_board = player->getCardsOnBoard();
  auto new_end = std::remove(cards_on_board.begin(), cards_on_board.end(), dead_creature);
  cards_on_board.erase(new_end, cards_on_board.end());
}

void Game::removeTemporaryCreatures(std::shared_ptr<Player> player)
{
  auto &field = player->getFieldZone();
  auto &battle = player->getBattleZone();

  for (int i = 0; i < Player::ZONE_SIZE_; ++i)
  {
    if (field[i] && field[i]->hasTrait("T"))
    {
      printMessage("I_TEMPORARY");
      player->addToGraveyard(field[i]);
      player->removeFieldCreature(i);
    }
    if (battle[i] && battle[i]->hasTrait("T"))
    {
      printMessage("I_TEMPORARY");
      player->addToGraveyard(battle[i]);
      player->removeBattleCreature(i);
    }
  }
}

void Game::reviveUndying(std::shared_ptr<Player> player)
{
  auto &graveyard = player->getGraveyard().getCreaturesInGraveyard();
  auto &field = player->getFieldZone();
  std::vector<std::shared_ptr<Creature>> toRevive;

  for (auto i = graveyard.rbegin(); i != graveyard.rend(); ++i)
  {
    if ((*i)->hasTrait("U"))
    {
      toRevive.push_back(*i);
    }
  }

  for (std::shared_ptr<Creature> creature : toRevive)
  {
    for (int i = 0; i < Player::ZONE_SIZE_; ++i)
    {
      if (!field[i])
      {
        creature->resetToBase();
        creature->removeTrait("U");
        field[i] = creature;
        printMessage("I_UNDYING");
        player->getGraveyardNonConst().removeCard(creature.get());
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

const std::shared_ptr<Player> Game::getPlayer1() const
{
  return player1_;
}
const std::shared_ptr<Player> Game::getPlayer2() const
{
  return player2_;
}
const std::shared_ptr<Player> Game::getAttacker() const
{
  return attacker_;
}
const std::shared_ptr<Player> Game::getDefender() const
{
  return defender_;
}

// non const for spells etc
std::shared_ptr<Player> Game::getPlayer1()
{
  return player1_;
}
std::shared_ptr<Player> Game::getPlayer2()
{
  return player2_;
}
std::shared_ptr<Player> Game::getAttacker()
{
  return attacker_;
}
std::shared_ptr<Player> Game::getDefender()
{
  return defender_;
}

// ideally this would be called when a creature takes damage
// can also be used to remove cretaure from field if they die due to effects and other stuf
// just set heapth to 0 and call
// make surer to print beforehand probabyl
void Game::getRidOfDeadCreatures()
{
  auto clearDeadCreaturesFor = [&](std::shared_ptr<Player> player)
  {
    auto &cards_on_board = player->getCardsOnBoard();

    for (int i = 0; i < Player::ZONE_SIZE_; ++i)
    {
      std::shared_ptr<Creature> field_creature = player->getFieldCreature(i);
      if (field_creature && field_creature->getCurrentHealth() <= 0)
      {
        player->addToGraveyard(field_creature);
        player->removeFieldCreature(i);

        auto new_end = std::remove(cards_on_board.begin(), cards_on_board.end(), field_creature);
        cards_on_board.erase(new_end, cards_on_board.end());
      }

      std::shared_ptr<Creature> battle_creature = player->getBattleCreature(i);
      if (battle_creature && battle_creature->getCurrentHealth() <= 0)
      {
        player->addToGraveyard(battle_creature);
        player->removeFieldCreature(i);

        auto new_end = std::remove(cards_on_board.begin(), cards_on_board.end(), battle_creature);
        cards_on_board.erase(new_end, cards_on_board.end());
      }
    }
  };

  clearDeadCreaturesFor(player1_);
  clearDeadCreaturesFor(player2_);
}
