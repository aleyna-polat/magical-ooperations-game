#ifndef OOP_EXCEPTION_HPP
#define OOP_EXCEPTION_HPP

#include <exception>
#include <string>

class OOPException : public std::exception
{
protected:
  std::string errorMessage_;

public:
  explicit OOPException(const std::string &message) : errorMessage_(message)
  {
  }

  const char *what() const noexcept override
  {
    return errorMessage_.c_str();
  }
};

#endif // !OOP_EXCEPTION_HPP
