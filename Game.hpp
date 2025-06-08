#ifndef GAME_HPP
#define GAME_HPP

#include "Config.hpp"
#include "Player.hpp"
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

  void handleTurn(Player *currentPlayer);
  void startBattlePhase();

  //------------------------------------------------------------------------------------------------------------------
  // This function determines if the game should end according to health, deck, number of rounds
  //
  // @return true if game is over
  bool checkGameOver();

  int getCurrentRound() const;

  void printDefenderBorder(int player_id);
  void printAttackerBorder(int player_id);
  void printFieldZone(Player *player);
  void printBattleZone(Player *player);

  void resolveAttack(std::shared_ptr<Creature> attacker, std::shared_ptr<Creature> defender);
  void deadCreature(Player *player, int slot);

  void removeTemporaryCreatures(Player *player);

  void reviveUndying(Player *player);
  bool getPrintBoardActive() const;

  const Config &getConfig() const;
  int getRoundNumber() const;

  const Player *getPlayer1() const;
  const Player *getPlayer2() const;
  const Player *getAttacker() const;
  const Player *getDefender() const;

  // todo do the above ones need to be const or maybe can spell be done without const?
  Player *getPlayer1();
  Player *getPlayer2();
  Player *getAttacker();
  Player *getDefender();

  // use this instead of the faulty functrions which dont transfer uniq ptr
  // set health to 0 - call
  void getRidOfDeadCreatures();
  void remCreature(Player *player, std::shared_ptr<Creature> creature, int slot, bool isFieldZone);
  void handleGameEnding();

private:
  std::unique_ptr<Player> player1_;
  std::unique_ptr<Player> player2_;
  Player *attacker_;
  Player *defender_;
  int current_round_;
  const Config &config_;
  bool game_ending_;
  bool print_board_;
  bool quit_req_by_user_ = false;
};

#endif // !GAME_HPP
