#pragma once

#include "AForm.hpp"
#include <string>

class ShrubberyCreationForm : public AForm
{
  public:
    ShrubberyCreationForm();
    ShrubberyCreationForm(const std::string &target);
    ShrubberyCreationForm(const ShrubberyCreationForm &other);

    ~ShrubberyCreationForm() override;

    ShrubberyCreationForm &operator=(const ShrubberyCreationForm &other);

  protected:
    void action() const override;

  private:
    const std::string _target;
};