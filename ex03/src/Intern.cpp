#include "Intern.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include <iostream>
#include <string>

Intern::Intern() = default;

Intern::Intern(const Intern &other) = default;

Intern::~Intern()
{
}

Intern &Intern::operator=(const Intern &other) = default;

AForm *Intern::makeForm(const std::string &fname, const std::string &ftarget) // NOLINT
{
    t_form_factory factories[] = {
        {"shrubbery creation", [](const std::string &target) -> AForm * { return new ShrubberyCreationForm(target); }},
        {"robotomy request", [](const std::string &target) -> AForm * { return new RobotomyRequestForm(target); }},
        {"presidential pardon",
         [](const std::string &target) -> AForm * { return new PresidentialPardonForm(target); }},
    };
    AForm *res = nullptr;

    for (const t_form_factory &factory : factories)
    {
        if (factory.name == fname)
        {
            res = factory.ffunc(ftarget);
            std::cout << "Intern creates " << *res << '\n';
            break;
        }
    }
    if (res == nullptr)
    {
        std::cout << "Intern failed to make " << fname << ", the type wasn't recognized\n";
    }
    return res;
}