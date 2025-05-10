#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <string>
#include <vector>

class Config
{
public:
  bool loadConfig(const std::string &dilePath);

  int getInitialHealth() const;
  int getMaxRounds() const;
  int getDeckSize() const;
  int getInitialMana() const;

  const std::vector<std::string> &getPlayer1DeckCardIDs() const;
  const std::vector<std::string> &getPlayer2DeckCardIDs() const;

private:
  int initMaxHealth_;
  int maxRounds_;
  int deckSize_;
  int initialMana_;
  std::vector<std::string> player1DeckCardIDs;
  std::vector<std::string> player2DeckCardIDs;
};

#endif // !CONFIG.HPP
