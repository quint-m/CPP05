#pragma once

#include "AForm.hpp"
#include <string>

class RobotomyRequestForm : public AForm
{
  public:
    RobotomyRequestForm();
    RobotomyRequestForm(const std::string &target);
    RobotomyRequestForm(const RobotomyRequestForm &other);

    ~RobotomyRequestForm() override;

    RobotomyRequestForm &operator=(const RobotomyRequestForm &other);

  protected:
    void action() const override;

  private:
    const std::string _target;
};