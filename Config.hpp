#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <map>
#include <string>
#include <vector>

class Config
{
public:
  Config();
  void loadGameConfig(const std::string &filePath);
  void loadMessageConfig(const std::string &filePath);

  int getInitialHealth() const;
  int getMaxRounds() const;
  int getDeckSize() const;
  int getInitialMana() const;

  const std::string &getGameConfigFilePath() const;

  const std::vector<std::string> &getPlayer1DeckCardIDs() const;
  const std::vector<std::string> &getPlayer2DeckCardIDs() const;

  std::string getMessage(const std::string &key) const;
  bool hasMessage(const std::string &key) const;

private:
  int init_max_health_;
  int max_rounds_;
  int deck_size_;
  int init_mana_;

  std::string game_config_file_path_;
  std::string message_config_file_path_;

  std::vector<std::string> player_1_deck_cards_IDs_;
  std::vector<std::string> player_2_deck_cards_IDs_;
  std::map<std::string, std::string> messages_;

  std::vector<std::string> parseDeckString(const std::string &line);
};

#endif // !CONFIG.HPP
