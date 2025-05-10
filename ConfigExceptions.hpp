#ifndef CONFIG_EXCEPTION_HPP
#define CONFIG_EXCEPTION_HPP

#include "OOPException.hpp"
#include <string>
class ConfigException : public OOPException
{
protected:
  std::string file_path_;

public:
  ConfigException(const std::string &message, const std::string &file_path = "")
      : OOPException(message), file_path_(file_path)
  {
  }

  const std::string &getFilePath() const
  {
    return file_path_;
  }

  virtual std::string getFormattedErrorMessage() const
  {
    std::string formatted_message = "[ERROR] " + std::string(what());
    if (!file_path_.empty())
    {
      formatted_message += " (file " + file_path_ + ")";
    }
    formatted_message += "\n";
    return formatted_message;
  }
};

class ConfigFileOpenException : public ConfigException
{
public:
  explicit ConfigFileOpenException(const std::string &file_path)
      : ConfigException("File could not be opened", file_path)
  {
  }
  std::string getFormattedErrorMessage() const override
  {
    return "[ERROR] Invalid file (" + file_path_ + "(.\n";
  }
};

class ConfigFileFormatException : public ConfigException
{
public:
  ConfigFileFormatException(const std::string &message, const std::string &file_path)
      : ConfigException(message, file_path)
  {
  }
};

class ConfigMagicNumberException : public ConfigFileFormatException
{
public:
  explicit ConfigMagicNumberException(const std::string &file_path)
      : ConfigFileFormatException("Incorrect magic number", file_path)
  {
  }

  std::string getFormattedErrorMessage() const override
  {
    return "[ERROR] Invalid file (" + file_path_ + ").\n";
  }
};

class MessageNotFoundException : public ConfigException
{
private:
  std::string message_key_;

public:
  MessageNotFoundException(const std::string &key, const std::string &config_file_path)
      : ConfigException("Message key not found: " + key, config_file_path), message_key_(key)
  {
  }

  const std::string &getKey() const
  {
    return message_key_;
  }

  std::string getFormattedErrorMessage() const override
  {
    return "[CRITICAL_CONFIG_ERROR] Message key '" + message_key_ + "' not found in (" + file_path_ + ").\n";
  }
};

#endif // !CONFIG_EXCEPTION_HPP
