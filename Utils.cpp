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
std::string getFullTraitName(std::string letter)
{
  // TODO maybe some defensive code
  char c = letter[0];
  switch (c)
  {
  case 'B':
    return "Brutal";
  case 'F':
    return "First Strike";
  case 'L':
    return "Life Steal";
  case 'V':
    return "Venomous";
  case 'R':
    return "Regenerate";
  case 'P':
    return "Poisoned";
  case 'U':
    return "Undying";
  case 'T':
    return "Temporary";
  case 'C':
    return "Challenger";
  case 'H':
    return "Haste";
  default:
    return "Unknown";
  }
}
} // namespace Utils
