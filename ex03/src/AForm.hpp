#pragma once

#include "Bureaucrat.hpp"
#include <cstdint>
#include <exception>
#include <ostream>
#include <string>

class Bureaucrat;

class AForm // NOLINT
{
  public:
    AForm();
    AForm(const std::string &name, unsigned int sgrade, unsigned int egrade);
    AForm(const AForm &other);
    virtual ~AForm() = 0;

    AForm &operator=(const AForm &other);

    [[nodiscard]] std::string getName() const;
    [[nodiscard]] uint32_t getSignGrade() const;
    [[nodiscard]] uint32_t getExecuteGrade() const;

    void beSigned(const Bureaucrat &bcrat);
    void execute(Bureaucrat const &executor) const;
    bool isSigned() const;

    class GradeTooHighException : public std::exception
    {
      public:
        [[nodiscard]] const char *what() const noexcept override;
    };

    class GradeTooLowException : public std::exception
    {
      public:
        [[nodiscard]] const char *what() const noexcept override;
    };

    class FormNotSignedException : public std::exception
    {
      public:
        [[nodiscard]] const char *what() const noexcept override;
    };

  protected:
    virtual void action() const = 0;

  private:
    const std::string _name; // NOLINT
    const uint32_t _sgrade;  // NOLINT
    const uint32_t _egrade;  // NOLINT
    bool _signed;
};

std::ostream &operator<<(std::ostream &oss, AForm &AForm);