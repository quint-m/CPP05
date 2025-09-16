#include "ShrubberyCreationForm.hpp"
#include "AForm.hpp"
#include <exception>
#include <fstream>

ShrubberyCreationForm::ShrubberyCreationForm() : ShrubberyCreationForm("home")
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target)
    : AForm("ShrubberyCreationForm", 145, 137), _target(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &other)
    : AForm("ShrubberyCreationForm", 145, 137), _target(other._target)
{
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
}

ShrubberyCreationForm &ShrubberyCreationForm::operator=(const ShrubberyCreationForm &other)
{
    if (this == &other)
    {
        return *this;
    }
    AForm::operator=(other);
    return *this;
}

void ShrubberyCreationForm::action() const
{
    std::ofstream tfile;

    tfile.open(_target + "_shrubbery");
    if (!tfile.is_open())
    {
        throw std::exception();
        return;
    }

    tfile << "       _-_\n";
    tfile << "    /~~   ~~\\\n";
    tfile << " /~~         ~~\\\n";
    tfile << "{               }\n";
    tfile << " \\  _-     -_  /\n";
    tfile << "   ~  \\\\ //  ~\n";
    tfile << " _- -   |   _- _\n";
    tfile << "   _ -  |  -_ \n";
    tfile << "       // \\\\\n";

    tfile.close();
}