#include "CommandParser.hpp"
#include "Command.hpp"
#include <algorithm>
#include <sstream>
#include <string>
#include <vector>
Command_ptr CommandParser::parse(const std::string &raw_userinput)
{
  std::string command_type;
  std::vector<std::string> params;
  std::istringstream userinput_stream(raw_userinput);

  if (!(userinput_stream >> command_type))
  {
    return nullptr;
  }

  std::transform(command_type.begin(), command_type.end(), command_type.begin(),
                 [](unsigned char c) { return std::tolower(c); });

  std::string temp_param;

  while (userinput_stream >> temp_param)
  {
    params.push_back(temp_param);
  }

  Command_ptr chosen_command = nullptr;

  if (command_type == "quit")
  {
    // return quit command pointer
  }
  else if (command_type == "help")
  {
  }
  else if (command_type == "graveyard")
  {
  }
  else if (command_type == "board")
  {
  }
  else if (command_type == "hand")
  {
  }
  else if (command_type == "info")
  {
  }
  else if (command_type == "redraw")
  {
  }
  else if (command_type == "status")
  {
  }
  else if (command_type == "done")
  {
  }
  else if (command_type == "battle")
  {
  }
  else if (command_type == "creature")
  {
  }
  else if (command_type == "spell")
  {
  }

  return chosen_command;
}
