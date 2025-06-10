#ifndef GAME_HPP
#define GAME_HPP

#include "Config.hpp"
#include "Player.hpp"
#include <memory>

enum class EmptyDeckBy {
  None,
  Attacker,
  Defender
};

class Game
{
public:
  // Constructor
  explicit Game(const Config &config);

  void printMessage(const std::string &key) const;
  void setGameEnding(bool flag);
  void setGameQuit();

  //------------------------------------------------------------------------------------------------------------------
  // This function toggles the print_board_ setting. If it was off, it turns it on and prints the board. If it was on,
  // it turns it off.
  //
  void togglePrintBoard();

  //------------------------------------------------------------------------------------------------------------------
  // This function prints the board to the screen
  //
  void printBoard();

  //------------------------------------------------------------------------------------------------------------------
  // This function starts the game: initialize players using values from config file
  //
  void runGame();

  //------------------------------------------------------------------------------------------------------------------
  // This function?
  //
  void nextRound();

  //------------------------------------------------------------------------------------------------------------------
  // This function switches roles (attacker/defender)
  //
  void switchRoles();

  void handleTurn(std::shared_ptr<Player> currentPlayer);
  void startBattlePhase();

  //------------------------------------------------------------------------------------------------------------------
  // This function determines if the game should end according to health, deck, number of rounds
  //
  // @return true if game is over
  bool checkGameOver();

  int getCurrentRound() const;

  void printDefenderBorder(int player_id);
  void printAttackerBorder(int player_id);
  void printFieldZone(std::shared_ptr<Player> player);
  void printBattleZone(std::shared_ptr<Player> player);

  void resolveAttack(std::shared_ptr<Creature> attacker, std::shared_ptr<Creature> defender);
  void deadCreature(std::shared_ptr<Player> player, int slot);

  void removeTemporaryCreatures(std::shared_ptr<Player> player);

  void reviveUndying(std::shared_ptr<Player> player);
  bool getPrintBoardActive() const;

  const Config &getConfig() const;
  int getRoundNumber() const;

  const std::shared_ptr<Player> getPlayer1() const;
  const std::shared_ptr<Player> getPlayer2() const;
  const std::shared_ptr<Player> getAttacker() const;
  const std::shared_ptr<Player> getDefender() const;

  // todo do the above ones need to be const or maybe can spell be done without const?
  std::shared_ptr<Player> getPlayer1();
  std::shared_ptr<Player> getPlayer2();
  std::shared_ptr<Player> getAttacker();
  std::shared_ptr<Player> getDefender();

  // use this instead of the faulty functrions which dont transfer uniq ptr
  // set health to 0 - call
  void getRidOfDeadCreatures();
  void remCreature(std::shared_ptr<Player> player, std::shared_ptr<Creature> creature, int slot, bool isFieldZone);
  void handleGameEnding();

private:
  std::shared_ptr<Player> player1_;
  std::shared_ptr<Player> player2_;
  std::shared_ptr<Player> attacker_;
  std::shared_ptr<Player> defender_;
  int current_round_;
  const Config &config_;
  bool game_ending_;
  bool print_board_;
  bool quit_req_by_user_;
  EmptyDeckBy empty_deck_by_;
};

#endif // !GAME_HPP
