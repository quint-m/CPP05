#include "PresidentialPardonForm.hpp"
#include "AForm.hpp"
#include <exception>
#include <fstream>
#include <iostream>

PresidentialPardonForm::PresidentialPardonForm() : PresidentialPardonForm("peter")
{
}

PresidentialPardonForm::PresidentialPardonForm(const std::string &target)
    : AForm("PresidentialPardonForm", 25, 5), _target(target)
{
}

PresidentialPardonForm::PresidentialPardonForm(const PresidentialPardonForm &other)
    : AForm("PresidentialPardonForm", 25, 5), _target(other._target)
{
}

PresidentialPardonForm::~PresidentialPardonForm()
{
}

PresidentialPardonForm &PresidentialPardonForm::operator=(const PresidentialPardonForm &other)
{
    if (this == &other)
    {
        return *this;
    }
    AForm::operator=(other);
    return *this;
}

void PresidentialPardonForm::action() const
{
    std::cout << _target << " you have been pardoned by Zaphod Beeblebrox\n";
}