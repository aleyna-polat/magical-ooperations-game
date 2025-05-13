#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include <string>
class CommandParser
{
  static CommandParser parse(const std::string &raw_userinput);
};

#endif // !COMMAND_PARSER_HPP
