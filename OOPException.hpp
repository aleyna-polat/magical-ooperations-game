#ifndef OOP_EXCEPTION_HPP
#define OOP_EXCEPTION_HPP

#include <exception>
#include <string>

class OOPException : public std::exception
{
public:
  [[nodiscard]] const char *what() const noexcept final;
  [[nodiscard]] int exit_code() const noexcept;

protected:
  OOPException(std::string message, int exit_code);

private:
  std::string error_message_;
  const int exit_code_;
};

class ConfigException : public OOPException
{
public:
  explicit ConfigException(const std::string &file_path);
};

#endif // !OOP_EXCEPTION_HPP
