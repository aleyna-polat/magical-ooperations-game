#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include "Command.hpp"
#include <string>
class CommandParser
{
public:
  static Command_ptr parse(const std::string &raw_userinput);
};

#endif // !COMMAND_PARSER_HPP
