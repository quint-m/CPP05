#include "Form.hpp"
#include "Bureaucrat.hpp"
#include <cstdint>
#include <iostream>
#include <ostream>

Form::Form() : Form("standard", 1, 1) {};

Form::Form(const std::string &name, uint32_t sgrade, uint32_t egrade)
    : _name(name), _sgrade(sgrade), _egrade(egrade), _signed(false)
{
    if (sgrade < Bureaucrat::HIGH_GRADE || egrade < Bureaucrat::HIGH_GRADE)
    {
        throw Form::GradeTooHighException();
    }
    if (sgrade > Bureaucrat::LOW_GRADE || egrade > Bureaucrat::LOW_GRADE)
    {
        throw Form::GradeTooLowException();
    }
};

Form::Form(const Form &other) = default;

Form::~Form() = default;

Form &Form::operator=(const Form &other)
{
    if (this == &other)
    {
        return *this;
    }
    return *this; // ? - nothing to assign, does the overload even make sense.
}

void Form::beSigned(const Bureaucrat &bcrat)
{
    if (bcrat.getGrade() > this->_sgrade)
    {
        throw Form::GradeTooLowException();
    }
    if (_signed) // ? - does the subject require this.
    {
        std::cout << "form is already signed\n";
        return;
    }
    this->_signed = true;
}

std::string Form::getName() const
{
    return _name;
}

uint32_t Form::getSignGrade() const
{
    return _sgrade;
}

uint32_t Form::getExecuteGrade() const
{
    return _egrade;
}

std::ostream &operator<<(std::ostream &oss, Form &form)
{
    return oss << form.getName() << " sign grade " << form.getSignGrade() << " execute grade "
               << form.getExecuteGrade();
}

const char *Form::GradeTooHighException::what() const noexcept
{
    return "Form grade is too high";
}

const char *Form::GradeTooLowException::what() const noexcept
{
    return "Form grade is too low";
}
