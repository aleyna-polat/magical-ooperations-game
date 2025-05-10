#include "Config.hpp"
#include <cstddef>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

Config::Config() : initMaxHealth_(0), maxRounds_(0), deckSize_(0), initialMana_(0)
{
  // i think the rest is default initialized empty
}

int Config::getInitialHealth() const
{
  return initMaxHealth_;
}
int Config::getMaxRounds() const
{
  return maxRounds_;
}
int Config::getDeckSize() const
{
  return deckSize_;
}
int Config::getInitialMana() const
{
  return initialMana_;
}
const std::vector<std::string> &Config::getPlayer1DeckCardIDs() const
{
  return player1DeckCardIDs_;
}
const std::vector<std::string> &Config::getPlayer2DeckCardIDs() const
{
  return player2DeckCardIDs_;
}

void Config::loadConfig(const std::string &filePath)
{
  gameConfigFilePath_ = filePath;
  std::ifstream configFile(filePath);
  if (!configFile.is_open())
  {
    // TODO throw ConfigFileOpenException(filePath);
  }

  std::string line;

  if (!std::getline(configFile, line) || line != "GAME")
  {
    configFile.close();
    // TODO throw ConfigMagicNumberExcpetion(filePath);
  }

  //<PLAYER_HEALTH>
  //<MAX_ROUNDS>
  //<DECK_SIZE>
  //<MANA_POOL_SIZE>

  player1DeckCardIDs_.clear();
  player2DeckCardIDs_.clear();

  std::getline(configFile, line);
  initMaxHealth_ = std::stoi(line);

  std::getline(configFile, line);
  maxRounds_ = std::stoi(line);

  std::getline(configFile, line);
  deckSize_ = std::stoi(line);

  std::getline(configFile, line);
  initialMana_ = std::stoi(line);

  std::getline(configFile, line);

  std::getline(configFile, line);
  player1DeckCardIDs_ = parseDeckString(line);

  std::getline(configFile, line);
  player2DeckCardIDs_ = parseDeckString(line);

  configFile.close();
}

std::vector<std::string> Config::parseDeckString(const std::string &line)
{
  std::vector<std::string> cardIDs;
  if (line.empty())
  {
    return cardIDs;
  }

  std::istringstream stream(line);
  std::string currentID;
  while (std::getline(stream, currentID, ';'))
  {
    if (!currentID.empty())
    {
      cardIDs.push_back(currentID);
    }
  }
  return cardIDs;
}

void Config::loadMessageConfig(const std::string &filePath)
{
  messageConfigFilePath_ = filePath;
  std::ifstream configFile(filePath);
  if (!configFile.is_open())
  {
    // TODO throw ConfigFileOpenException(filePath)
  }

  std::string line;

  if (!std::getline(configFile, line) || line != "MESSAGE")
  {
    configFile.close();
    // TODO throw ConfigMagicNumberExcpetion(filePath);
  }

  messages_.clear();

  while (std::getline(configFile, line))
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

  configFile.close();
}

std::string Config::getMessage(const std::string &key)
{
  auto iterator = messages_.find(key);
  if (iterator != messages_.end())
  {
    return iterator->second;
  }

  // TODO throw MessageNotFoundExcpetion(key, messageConfigFilePath_);
}

bool Config::hasMessage(const std::string &key) const
{
  return messages_.count(key) > 0;
}
