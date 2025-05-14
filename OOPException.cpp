#include "OOPException.hpp"

OOPException::OOPException(std::string message, int exit_code) :
      error_message_(std::move(message)),
      exit_code_(exit_code)
{
}

const char *OOPException::what() const noexcept
{
  return error_message_.c_str();
}

int OOPException::exit_code() const noexcept
{
  return exit_code_;
}

ConfigException::ConfigException(const std::string &file_path) :
      OOPException("[ERROR] Invalid file_path (" + file_path + ").\n", 3)
{
}
