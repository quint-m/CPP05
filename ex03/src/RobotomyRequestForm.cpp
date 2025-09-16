#include "RobotomyRequestForm.hpp"
#include "AForm.hpp"
#include <exception>
#include <fstream>
#include <iostream>

RobotomyRequestForm::RobotomyRequestForm() : RobotomyRequestForm("john")
{
}

RobotomyRequestForm::RobotomyRequestForm(const std::string &target)
    : AForm("RobotomyRequestForm", 72, 45), _target(target)
{
}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm &other)
    : AForm("RobotomyRequestForm", 72, 45), _target(other._target)
{
}

RobotomyRequestForm::~RobotomyRequestForm()
{
}

RobotomyRequestForm &RobotomyRequestForm::operator=(const RobotomyRequestForm &other)
{
    if (this == &other)
    {
        return *this;
    }
    AForm::operator=(other);
    return *this;
}

void RobotomyRequestForm::action() const
{
    std::cout << "Bzzzz... Drrrr... Vrrrr... (drilling noises)\n";
    if (rand() % 2 == 0)
    {
        std::cout << _target << " has been successfully robotomized!\n";
    }
    else
    {
        std::cout << "The robotomy of " << _target << " has failed.\n";
    }
}