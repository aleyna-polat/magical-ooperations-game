#include "Utils.hpp"
#include <iostream>

namespace Utils
{
void printFormattedMessage(const std::string &message_text, const std::string &message_key)
{
  char type_abbreviation;
  std::string printin_prefix = "";
  if (message_key.empty())
  {
    // TODO exception
  }
  type_abbreviation = message_key[0];

  if (type_abbreviation == 'E')
  {
    printin_prefix = "[ERROR] ";
  }
  else if (type_abbreviation == 'I')
  {
    printin_prefix = "[INFO] ";
  }
  else
  {
    // descriptions dont have a printing prefix
  }

  std::cout << printin_prefix << message_text << std::endl;
}
} // namespace Utils
