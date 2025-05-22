#include "Utils.hpp"

namespace Utils
{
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
