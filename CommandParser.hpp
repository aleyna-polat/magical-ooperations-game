#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include "Command.hpp"
#include <string>

/// @brief parses the user input
class CommandParser
{
public:
  /// @brief parses the user input and generates the right command helper oject
  /// @param raw_userinput unfiltered user input
  /// @return a pointer to the helper oject that has been created
  static Command_ptr parse(const std::string &raw_userinput);
};

#endif // !COMMAND_PARSER_HPP
