#ifndef GAME_HPP
#define GAME_HPP

#include "Config.hpp"
class Game
{
public:
  explicit Game(const Config &config);

  void printMessage(const std::string &key) const;
  void setGameEnding(bool flag);
  void togglePrintBoard();
  void printBoard();

  void printDefenderBorder(int player_id);
  void printAttackerBorder(int player_id);
  void printFieldZone(int player_id);
  void printCardInSlot(int slot, int player_id, int line);
  void printBattleZone(int player_id);
  void printBattleCardInSlot(int slot, int player_id, int line);
  void printBorderA(void);
  void printBorderB();


private:
  const Config &config_;
  bool game_ending_;
  bool print_board_;
};

#endif // !GAME_HPP
