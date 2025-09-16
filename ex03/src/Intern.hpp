#pragma once

#include "AForm.hpp"
#include <string>

using t_form_factory = struct FormFactory
{
    std::string name;
    AForm *(*ffunc)(const std::string &target);
};

class Intern // NOLINT
{
  public:
    Intern();
    Intern(const Intern &other);
    ~Intern();

    Intern &operator=(const Intern &other);

    AForm *makeForm(const std::string &fname, const std::string &ftarget);
};