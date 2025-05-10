#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <map>
#include <string>
#include <vector>

class Config
{
public:
  bool loadConfig(const std::string &filePath);
  bool loadMessageConfig(const std::string &filePath);

  int getInitialHealth() const;
  int getMaxRounds() const;
  int getDeckSize() const;
  int getInitialMana() const;

  const std::vector<std::string> &getPlayer1DeckCardIDs() const;
  const std::vector<std::string> &getPlayer2DeckCardIDs() const;

  std::string getMessage(const std::string &key) const;
  bool hasMessage(std::string &key) const;

private:
  int initMaxHealth_;
  int maxRounds_;
  int deckSize_;
  int initialMana_;
  std::vector<std::string> player1DeckCardIDs;
  std::vector<std::string> player2DeckCardIDs;
  std::map<std::string, std::string> messages_;
};

#endif // !CONFIG.HPP
