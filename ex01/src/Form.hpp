#pragma once

#include "Bureaucrat.hpp"
#include <cstdint>
#include <exception>
#include <ostream>
#include <string>

class Bureaucrat;

class Form // NOLINT
{
  public:
    Form();
    Form(const std::string &name, unsigned int sgrade, unsigned int egrade);
    Form(const Form &other);
    ~Form();

    Form &operator=(const Form &other);

    [[nodiscard]] std::string getName() const;
    [[nodiscard]] uint32_t getSignGrade() const;
    [[nodiscard]] uint32_t getExecuteGrade() const;

    void beSigned(const Bureaucrat &bcrat);

    class GradeTooHighException : std::exception
    {
      public:
        [[nodiscard]] const char *what() const noexcept override;
    };

    class GradeTooLowException : std::exception
    {
      public:
        [[nodiscard]] const char *what() const noexcept override;
    };

  private:
    const std::string _name; // NOLINT
    const uint32_t _sgrade;  // NOLINT
    const uint32_t _egrade;  // NOLINT
    bool _signed;
};

std::ostream &operator<<(std::ostream &oss, Form &form);