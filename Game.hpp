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
  void startGame();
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

  int getCurrentRound();

  void printDefenderBorder(int player_id);
  void printAttackerBorder(int player_id);
  void printFieldZone(int player_id);
  void printCardInSlot(int slot, int player_id, int line);
  void printBattleZone(int player_id);
  void printBattleCardInSlot(int slot, int player_id, int line);
  void printBorderA(void);
  void printBorderB();

  void resolveAttack(Creature *attacker, Creature *defender);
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

  //todo do the above ones need to be const or maybe can spell be done without const?
  Player* getPlayer1();
  Player* getPlayer2();
  Player* getAttacker();
  Player* getDefender();

private:
  std::unique_ptr<Player> player1_;
  std::unique_ptr<Player> player2_;
  Player *attacker_;
  Player *defender_;

  int current_round_;
  bool is_game_over_;

  const Config &config_;
  bool game_ending_;
  bool print_board_;
};

#endif // !GAME_HPP
