#include "Config.hpp"
#include <cstddef>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

Config::Config() : init_max_health_(0), max_rounds_(0), deck_size_(0), init_mana_(0)
{
  // i think the rest is default initialized empty
}

int Config::getInitialHealth() const
{
  return init_max_health_;
}
int Config::getMaxRounds() const
{
  return max_rounds_;
}
int Config::getDeckSize() const
{
  return deck_size_;
}
int Config::getInitialMana() const
{
  return init_mana_;
}
const std::vector<std::string> &Config::getPlayer1DeckCardIDs() const
{
  return player_1_deck_cards_IDs_;
}
const std::vector<std::string> &Config::getPlayer2DeckCardIDs() const
{
  return player_2_deck_cards_IDs_;
}

void Config::loadGameConfig(const std::string &filePath)
{
  game_config_file_path_ = filePath;
  std::ifstream config_file(game_config_file_path_);
  if (!config_file.is_open())
  {
    // TODO throw config_fileOpenException(game_config_file_path_);
  }

  std::string line;

  if (!std::getline(config_file, line) || line != "GAME")
  {
    config_file.close();
    // TODO throw ConfigMagicNumberExcpetion(game_config_file_path_);
  }

  //<PLAYER_HEALTH>
  //<MAX_ROUNDS>
  //<DECK_SIZE>
  //<MANA_POOL_SIZE>

  player_1_deck_cards_IDs_.clear();
  player_2_deck_cards_IDs_.clear();

  std::getline(config_file, line);
  init_max_health_ = std::stoi(line);

  std::getline(config_file, line);
  max_rounds_ = std::stoi(line);

  std::getline(config_file, line);
  deck_size_ = std::stoi(line);

  std::getline(config_file, line);
  init_mana_ = std::stoi(line);

  std::getline(config_file, line);

  std::getline(config_file, line);
  player_1_deck_cards_IDs_ = parseDeckString(line);

  std::getline(config_file, line);
  player_2_deck_cards_IDs_ = parseDeckString(line);

  config_file.close();
}

std::vector<std::string> Config::parseDeckString(const std::string &line)
{
  std::vector<std::string> card_IDs;
  if (line.empty())
  {
    return card_IDs;
  }

  std::istringstream stream(line);
  std::string current_ID;
  while (std::getline(stream, current_ID, ';'))
  {
    if (!current_ID.empty())
    {
      card_IDs.push_back(current_ID);
    }
  }
  return card_IDs;
}

void Config::loadMessageConfig(const std::string &filePath)
{
  message_config_file_path_ = filePath;
  std::ifstream config_file(message_config_file_path_);
  if (!config_file.is_open())
  {
    // TODO throw config_fileOpenException(message_config_file_path_)
  }

  std::string line;

  if (!std::getline(config_file, line) || line != "MESSAGE")
  {
    config_file.close();
    // TODO throw ConfigMagicNumberExcpetion(message_config_file_path_);
  }

  messages_.clear();

  while (std::getline(config_file, line))
  {
    if (line.empty())
    {
      continue;
    }

    std::size_t delimiter_position = line.find(':');
    std::string message_key = line.substr(0, delimiter_position);
    std::string message_value = line.substr(delimiter_position + 1);

    messages_[message_key] = message_value;
  }

  config_file.close();
}

std::string Config::getMessage(const std::string &key)
{
  auto iterator = messages_.find(key);
  if (iterator != messages_.end())
  {
    return iterator->second;
  }

  // TODO throw MessageNotFoundExcpetion(key, message_config_file_path_);
}

bool Config::hasMessage(const std::string &key) const
{
  return messages_.count(key) > 0;
}
