#pragma once

#include "AForm.hpp"
#include <string>

class PresidentialPardonForm : public AForm
{
  public:
    PresidentialPardonForm();
    PresidentialPardonForm(const std::string &target);
    PresidentialPardonForm(const PresidentialPardonForm &other);

    ~PresidentialPardonForm() override;

    PresidentialPardonForm &operator=(const PresidentialPardonForm &other);

  protected:
    void action() const override;

  private:
    const std::string _target;
};