#pragma once

#include <exception>
#include <ostream>
#include <string>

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

  private:
    const std::string _name;
    unsigned int _grade;

    static const unsigned int HIGH_GRADE = 1;
    static const unsigned int LOW_GRADE = 150;
};

std::ostream &operator<<(std::ostream &oss, const Bureaucrat &bureaucrat);