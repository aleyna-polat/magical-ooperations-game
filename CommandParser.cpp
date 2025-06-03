#include "CommandParser.hpp"
#include "BoardCommand.hpp"
#include "Command.hpp"
#include "CreatureCommand.hpp"
#include "DoneCommand.hpp"
#include "GraveyardCommand.hpp"
#include "HandCommand.hpp"
#include "HelpCommand.hpp"
#include "InfoCommand.hpp"
#include "QuitCommand.hpp"
#include "RedrawCommand.hpp"
#include "StatusCommand.hpp"
#include "BattleCommand.hpp"
#include "SpellCommand.hpp"
#include <algorithm>
#include <iostream>
#include <memory>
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

  // STOLEN FROM THE INTERNET TODO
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
    chosen_command = std::make_unique<QuitCommand>(params);
  }
  else if (command_type == "help")
  {
    chosen_command = std::make_unique<HelpCommand>(params);
  }
  else if (command_type == "graveyard")
  {
    chosen_command = std::make_unique<GraveyardCommand>(params);
  }
  else if (command_type == "board")
  {
    chosen_command = std::make_unique<BoardCommand>(params);
  }
  else if (command_type == "hand")
  {
    chosen_command = std::make_unique<HandCommand>(params);
  }
  else if (command_type == "info")
  {
    chosen_command = std::make_unique<InfoCommand>(params);
  }
  else if (command_type == "redraw")
  {
    chosen_command = std::make_unique<RedrawCommand>(params);
  }
  else if (command_type == "status")
  {
    chosen_command = std::make_unique<StatusCommand>(params);
  }
  else if (command_type == "done")
  {
    chosen_command = std::make_unique<DoneCommand>(params);
  }
  else if (command_type == "battle")
  {
    chosen_command = std::make_unique<BattleCommand>(params);
  }
  else if (command_type == "creature")
  {
    chosen_command = std::make_unique<CreatureCommand>(params);
  }
  else if (command_type == "spell")
  {
    chosen_command = std::make_unique<SpellCommand>(params);
  }

  return chosen_command;
}
