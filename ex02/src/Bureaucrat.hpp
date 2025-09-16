#pragma once

#include "AForm.hpp"
#include <exception>
#include <ostream>
#include <string>

class AForm;

class Bureaucrat
{
  public:
    Bureaucrat();
    Bureaucrat(const std::string &name, unsigned int grade);
    Bureaucrat(const Bureaucrat &other);
    ~Bureaucrat();

    Bureaucrat &operator=(const Bureaucrat &other);

    [[nodiscard]] std::string getName() const;
    [[nodiscard]] unsigned int getGrade() const;

    void increaseGrade(unsigned int amnt);
    void decreaseGrade(unsigned int amnt);
    void signForm(AForm &form);
    void executeForm(const AForm &form) const;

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

    static const unsigned int HIGH_GRADE = 1;
    static const unsigned int LOW_GRADE = 150;

  private:
    const std::string _name;
    unsigned int _grade;
};

std::ostream &operator<<(std::ostream &oss, const Bureaucrat &bureaucrat);