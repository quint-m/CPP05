#include "Bureaucrat.hpp"

#include <exception>
#include <iostream>
#include <ostream>

Bureaucrat::Bureaucrat() : Bureaucrat("default", LOW_GRADE)
{
}

Bureaucrat::Bureaucrat(const std::string &name, unsigned int grade) : _name(name)
{
    if (grade > Bureaucrat::LOW_GRADE)
    {
        throw Bureaucrat::GradeTooLowException();
    }
    if (grade < Bureaucrat::HIGH_GRADE)
    {
        throw Bureaucrat::GradeTooHighException();
    }
    this->_grade = grade;
}

Bureaucrat::Bureaucrat(const Bureaucrat &other) = default;

Bureaucrat::~Bureaucrat() = default;

Bureaucrat &Bureaucrat::operator=(const Bureaucrat &other)
{
    if (&other == this)
    {
        return *this;
    }
    this->_grade = other._grade;
    return *this;
}

std::ostream &operator<<(std::ostream &oss, const Bureaucrat &bureaucrat)
{
    return oss << bureaucrat.getName() << ", bureaucrat grade " << bureaucrat.getGrade() << '.';
}

void Bureaucrat::increaseGrade(unsigned int amnt)
{
    if (amnt >= _grade || _grade - amnt < HIGH_GRADE)
    {
        throw Bureaucrat::GradeTooHighException();
    }
    _grade -= amnt;
}

void Bureaucrat::decreaseGrade(unsigned int amnt)
{
    if (_grade + amnt > Bureaucrat::LOW_GRADE)
    {
        throw Bureaucrat::GradeTooLowException();
    }
    _grade += amnt;
}

void Bureaucrat::signForm(AForm &form)
{
    try
    {
        form.beSigned(*this);
        std::cout << _name << " signed " << form.getName() << '\n';
    }
    catch (AForm::GradeTooLowException &e)
    {
        std::cout << _name << " couldn't sign " << form.getName() << " because " << e.what() << '\n';
    }
}

void Bureaucrat::executeForm(const AForm &form) const
{
    try
    {
        form.execute(*this);
        std::cout << _name << " executed " << form.getName() << '\n';
    }
    catch (AForm::GradeTooLowException &e)
    {
        std::cout << _name << " failed to execute form: " << e.what() << '\n';
    }
    catch (AForm::FormNotSignedException &e)
    {
        std::cout << _name << " failed to execute form: " << e.what() << '\n';
    }
    catch (...)
    {
        std::cout << " unknown error occurred during form execution\n";
    }
}

std::string Bureaucrat::getName() const
{
    return this->_name;
}

unsigned int Bureaucrat::getGrade() const
{
    return this->_grade;
}

const char *Bureaucrat::GradeTooHighException::what() const noexcept
{
    return "Grade is too high";
}

const char *Bureaucrat::GradeTooLowException::what() const noexcept
{
    return "Grade is too low";
}