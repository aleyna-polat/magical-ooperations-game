#ifndef CONFIG_HPP
#define CONFIG_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// this header file is for the config class. this class is there to read and parse the config files at the start of the
// game and make sure every starting variable is set correctly
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#include <map>
#include <string>
#include <vector>

/// @brief reads the config files, parses them and stores the relevant data
class Config
{
public:
  Config();
  /// @brief laoads the game config file and parses it
  /// @param file_path the path to the game config file
  void loadGameConfig(const std::string &file_path);

  /// @brief loads the message file and parses it
  /// @param file_path the path to the message config file
  void loadMessageConfig(const std::string &file_path);

  /// @brief getter for the initial health
  /// @return init_max_health
  int getInitialHealth() const;

  /// @brief getter for the maximum rounds
  /// @return max_rounds_
  int getMaxRounds() const;

  /// @brief getter for the deck size
  /// @return deck_size_
  int getDeckSize() const;

  /// @brief getter for the inital mana
  /// @return init_mana_
  int getInitialMana() const;

  /// @brief getter for the game config file path
  /// @return the file path
  const std::string &getGameConfigFilePath() const;

  /// @brief getter for a list of the IDs in the first players deck
  /// @return a vector of card IDs
  const std::vector<std::string> &getPlayer1DeckCardIDs() const;

  /// @brief getter for a list of the IDs in the second players deck
  /// @return a vector of card IDs
  const std::vector<std::string> &getPlayer2DeckCardIDs() const;

  /// @brief get the message to a corresponing key.
  /// @param key the key for the message
  /// @return the message as a string
  std::string getMessage(const std::string &key) const;

  /// @brief checks wether the message to a key exists
  /// @param key the key to the message
  /// @return bool if the message exists
  bool hasMessage(const std::string &key) const;

private:
  int init_max_health_; /// the initial maximum health of the players
  int max_rounds_;      /// the maximum rounds the game should go
  int deck_size_;       /// the maximum deck size
  int init_mana_;       /// the initial mana of the players

  std::string game_config_file_path_;    /// the path to the game config file
  std::string message_config_file_path_; /// the path to the message config file

  std::vector<std::string> player_1_deck_cards_IDs_; /// a vector of the first players deck
  std::vector<std::string> player_2_deck_cards_IDs_; /// a vector of the seconf players deck
  std::map<std::string, std::string> messages_;

  /// @brief parses the deck string from the file and writes it into the class memeber
  /// @param line the line of card ids in the file
  /// @return a vector of card IDs that correspond to a deck
  std::vector<std::string> parseDeckString(const std::string &line);
};

#endif // !CONFIG.HPP
