#ifndef OOP_EXCEPTION_HPP
#define OOP_EXCEPTION_HPP

//---------------------------------------------------------------------------------------------------------------------
//
// here the custom exception are defined. they are used to handle unwanted situations in the code, like the file not
// opening
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#include <exception>
#include <string>

/// @brief a custom exception for this program
class OOPException : public std::exception
{
public:
  /// @brief returns the error message as a c string
  /// @return the error message as a c string
  [[nodiscard]] const char *what() const noexcept final;

  /// @brief return the exit code
  /// @return the exit code
  [[nodiscard]] int exit_code() const noexcept;

protected:
  /// @brief constructor for the exception
  /// @param message the chosen error message
  /// @param exit_code the chosen exie code
  OOPException(std::string message, int exit_code);

private:
  std::string error_message_; /// the error message for the exception
  const int exit_code_;       /// the exit code for the exception
};

/// @brief exception for the config files, mostly just when they dont open
class ConfigException : public OOPException
{
public:
  /// @brief constructor for the config exception class
  /// @file_path the file path that was tried to open. used to construct the error message
  explicit ConfigException(const std::string &file_path);
};

#endif // !OOP_EXCEPTION_HPP
