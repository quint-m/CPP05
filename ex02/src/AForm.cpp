#include "AForm.hpp"
#include "Bureaucrat.hpp"
#include <cstdint>
#include <iostream>
#include <ostream>

AForm::AForm() : AForm("standard", 1, 1) {};

AForm::AForm(const std::string &name, uint32_t sgrade, uint32_t egrade)
    : _name(name), _sgrade(sgrade), _egrade(egrade), _signed(false)
{
    if (sgrade < Bureaucrat::HIGH_GRADE || egrade < Bureaucrat::HIGH_GRADE)
    {
        throw AForm::GradeTooHighException();
    }
    if (sgrade > Bureaucrat::LOW_GRADE || egrade > Bureaucrat::LOW_GRADE)
    {
        throw AForm::GradeTooLowException();
    }
};

AForm::AForm(const AForm &other) = default;

AForm::~AForm() = default;

AForm &AForm::operator=(const AForm &other)
{
    if (this == &other)
    {
        return *this;
    }
    return *this; // ? - nothing to assign, does the overload even make sense.
}

void AForm::beSigned(const Bureaucrat &bcrat)
{
    if (bcrat.getGrade() > this->_sgrade)
    {
        throw AForm::GradeTooLowException();
    }
    if (_signed) // ? - does the subject require this.
    {
        std::cout << "AForm is already signed\n";
        return;
    }
    this->_signed = true;
}

void AForm::execute(const Bureaucrat &executor) const
{
    if (!_signed)
    {
        throw AForm::FormNotSignedException();
    }
    if (executor.getGrade() > this->_egrade)
    {
        throw AForm::GradeTooLowException();
    }
    this->action();
}

std::string AForm::getName() const
{
    return _name;
}

uint32_t AForm::getSignGrade() const
{
    return _sgrade;
}

bool AForm::isSigned() const
{
    return _signed;
}

uint32_t AForm::getExecuteGrade() const
{
    return _egrade;
}

std::ostream &operator<<(std::ostream &oss, AForm &AForm)
{
    return oss << AForm.getName() << " sign grade " << AForm.getSignGrade() << " execute grade "
               << AForm.getExecuteGrade();
}

const char *AForm::GradeTooHighException::what() const noexcept
{
    return "AForm grade is too high!";
}

const char *AForm::GradeTooLowException::what() const noexcept
{
    return "AForm grade is too low!";
}

const char *AForm::FormNotSignedException::what() const noexcept
{
    return "Form is not signed";
}