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

private:
  const Config &config_;
  bool game_ending_;
  bool print_board_;
};

#endif // !GAME_HPP
