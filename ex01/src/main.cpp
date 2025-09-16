#include "Bureaucrat.hpp"
#include "Form.hpp"
#include <cstdint>
#include <functional>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <string>

// ANSI color codes
#define RESET "\033[0m"
#define GREEN "\033[1;32m"
#define RED "\033[1;31m"

static int t_passed = 0;
static int t_total = 0;

std::string capture(const std::function<void()> &func)
{
    std::streambuf *orig = std::cout.rdbuf();
    std::ostringstream capture;

    std::cout.rdbuf(capture.rdbuf());
    func();
    std::cout.rdbuf(orig);

    return capture.str();
}

void result(const std::string &msg, bool passed)
{
    t_total++;
    if (passed)
    {
        std::cout << GREEN << "[passed]" << RESET << " " << msg << '\n';
        t_passed++;
        return;
    }
    std::cout << RED << "[failed]" << RESET << " " << msg << '\n';
}

void test_bureaucrat_construction()
{
    std::cout << "\n=== Testing Bureaucrat Construction ===\n";
    try
    {
        uint32_t bobGrade = 50;
        Bureaucrat bob("Bob", bobGrade);
        result("Valid bureaucrat construction", bob.getName() == "Bob" && bob.getGrade() == bobGrade);
    }
    catch (...)
    {
        result("Valid bureaucrat construction", false);
    }

    try
    {
        Bureaucrat defaultBur;
        bool passed = (defaultBur.getName() == "default" && defaultBur.getGrade() == Bureaucrat::LOW_GRADE);
        result("Default constructor", passed);
    }
    catch (...)
    {
        result("Default constructor", false);
    }

    try
    {
        Bureaucrat invalid("Invalid", 0);
        result("Grade too high exception (0)", false);
    }
    catch (const Bureaucrat::GradeTooHighException &)
    {
        result("Grade too high exception (0)", true);
    }
    catch (...)
    {
        result("Grade too high exception (0)", false);
    }

    try
    {
        Bureaucrat invalid("Invalid", Bureaucrat::LOW_GRADE + 1);
        result("Grade too low exception (151)", false);
    }
    catch (const Bureaucrat::GradeTooLowException &)
    {
        result("Grade too low exception (151)", true);
    }
    catch (...)
    {
        result("Grade too low exception (151)", false);
    }

    try
    {
        Bureaucrat highest("Highest", Bureaucrat::HIGH_GRADE);
        Bureaucrat lowest("Lowest", Bureaucrat::LOW_GRADE);
        bool passed = (highest.getGrade() == Bureaucrat::HIGH_GRADE && lowest.getGrade() == Bureaucrat::LOW_GRADE);
        result("Boundary grade values (1 and 150)", passed);
    }
    catch (...)
    {
        result("Boundary grade values (1 and 150)", false);
    }
}

void test_bureaucrat_grade_modification()
{
    std::cout << "\n=== Testing Grade Modification ===\n";
    uint32_t bobGrade = 50;
    try
    {
        Bureaucrat bob("Bob", bobGrade);
        bob.increaseGrade(10);
        result("Valid grade increase", bob.getGrade() == 40);
    }
    catch (...)
    {
        result("Valid grade increase", false);
    }

    try
    {
        Bureaucrat bob("Bob", bobGrade);
        bob.decreaseGrade(10);
        result("Valid grade decrease", bob.getGrade() == 60);
    }
    catch (...)
    {
        result("Valid grade decrease", false);
    }

    try
    {
        Bureaucrat bob("Bob", 2);
        bob.increaseGrade(2);
        result("Grade increase too high", false);
    }
    catch (const Bureaucrat::GradeTooHighException &)
    {
        result("Grade increase too high", true);
    }
    catch (...)
    {
        result("Grade increase too high", false);
    }

    try
    {
        Bureaucrat bob("Bob", Bureaucrat::LOW_GRADE - 1);
        bob.decreaseGrade(2);
        result("Grade decrease too low", false);
    }
    catch (const Bureaucrat::GradeTooLowException &)
    {
        result("Grade decrease too low", true);
    }
    catch (...)
    {
        result("Grade decrease too low", false);
    }

    try
    {
        Bureaucrat top("Top", Bureaucrat::HIGH_GRADE);
        top.increaseGrade(1);
        result("Increase from grade 1", false);
    }
    catch (const Bureaucrat::GradeTooHighException &)
    {
        result("Increase from grade 1", true);
    }
    catch (...)
    {
        result("Increase from grade 1", false);
    }

    try
    {
        Bureaucrat bottom("Bottom", Bureaucrat::LOW_GRADE);
        bottom.decreaseGrade(1);
        result("Decrease from grade 150", false);
    }
    catch (const Bureaucrat::GradeTooLowException &)
    {
        result("Decrease from grade 150", true);
    }
    catch (...)
    {
        result("Decrease from grade 150", false);
    }
}

void test_form_construction()
{
    std::cout << "\n=== Testing Form Construction ===\n";
    try
    {
        Form form("FormA", 50, 30);
        result("Valid form construction", form.getName() == "FormA");
    }
    catch (...)
    {
        result("Valid form construction", false);
    }

    try
    {
        Form defaultForm;
        result("Form default constructor", defaultForm.getName() == "standard");
    }
    catch (...)
    {
        result("Form default constructor", false);
    }

    try
    {
        Form form("Invalid", Bureaucrat::HIGH_GRADE - 1, 50);
        result("Form sign grade too high (0)", false);
    }
    catch (const Form::GradeTooHighException &)
    {
        result("Form sign grade too high (0)", true);
    }
    catch (...)
    {
        result("Form sign grade too high (0)", false);
    }

    try
    {
        Form form("Invalid", 50, Bureaucrat::HIGH_GRADE - 1);
        result("Form execute grade too high (0)", false);
    }
    catch (const Form::GradeTooHighException &)
    {
        result("Form execute grade too high (0)", true);
    }
    catch (...)
    {
        result("Form execute grade too high (0)", false);
    }

    try
    {
        Form form("Invalid", Bureaucrat::LOW_GRADE + 1, 50);
        result("Form sign grade too low (151)", false);
    }
    catch (const Form::GradeTooLowException &)
    {
        result("Form sign grade too low (151)", true);
    }
    catch (...)
    {
        result("Form sign grade too low (151)", false);
    }

    try
    {
        Form form("Invalid", 50, Bureaucrat::LOW_GRADE + 1);
        result("Form execute grade too low (151)", false);
    }
    catch (const Form::GradeTooLowException &)
    {
        result("Form execute grade too low (151)", true);
    }
    catch (...)
    {
        result("Form execute grade too low (151)", false);
    }

    try
    {
        Form form1("Boundary1", 1, 1);
        Form form2("Boundary2", 150, 150);
        bool passed = (form1.getName() == "Boundary1" && form2.getName() == "Boundary2");
        result("Form boundary grade values", passed);
    }
    catch (...)
    {
        result("Form boundary grade values", false);
    }
}

void test_form_signing()
{
    std::cout << "\n=== Testing Form Signing ===\n";
    std::string output;

    try
    {
        Bureaucrat bob("Bob", 30);
        Form form("FormA", 50, 40);
        output = capture([&bob, &form]() -> void { bob.signForm(form); });
        result("Successful form signing", output.find("Bob signed") != std::string::npos);
    }
    catch (...)
    {
        result("Successful form signing", false);
    }

    try
    {
        Bureaucrat bob("Bob", 100);
        Form form("FormB", 50, 40);
        output = capture([&bob, &form]() -> void { bob.signForm(form); });
        result("Form signing with insufficient grade", output.find("Bob couldn't sign") != std::string::npos);
    }
    catch (...)
    {
        result("Form signing with insufficient grade", false);
    }

    try
    {
        Bureaucrat bob("Bob", 30);
        Form form("FormC", 50, 40);
        form.beSigned(bob);
        result("Direct beSigned with sufficient grade", true);
    }
    catch (...)
    {
        result("Direct beSigned with sufficient grade", false);
    }

    try
    {
        Bureaucrat bob("Bob", 100);
        Form form("FormD", 50, 40);
        form.beSigned(bob);
        result("Direct beSigned with insufficient grade", false);
    }
    catch (const Form::GradeTooLowException &)
    {
        result("Direct beSigned with insufficient grade", true);
    }
    catch (...)
    {
        result("Direct beSigned with insufficient grade", false);
    }

    try
    {
        Bureaucrat bob("Bob", 50);
        Form form("FormE", 50, 40);
        output = capture([&bob, &form]() -> void { bob.signForm(form); });
        result("Signing with exact required grade", output.find("Bob signed") != std::string::npos);
    }
    catch (...)
    {
        result("Signing with exact required grade", false);
    }
}

void test_output_operators()
{
    std::cout << "\n=== Testing Output Operators ===\n";
    std::string output;

    try
    {
        Bureaucrat bob("Bob", 42);
        output = capture([&bob]() -> void { std::cout << bob << "\n"; });
        result("Bureaucrat output operator", output == "Bob, bureaucrat grade 42.\n");
    }
    catch (...)
    {
        result("Bureaucrat output operator", false);
    }

    try
    {
        Form form("formA", 10, 10);
        output = capture([&form]() -> void { std::cout << form << "\n"; });
        result("Form output operator", output == "formA sign grade 10 execute grade 10\n");
    }
    catch (...)
    {
        result("Form output operator", false);
    }
}

void test_exception_messages()
{
    std::cout << "\n=== Testing Exception Messages ===\n";
    try
    {
        Bureaucrat invalid("Invalid", 0);
    }
    catch (const Bureaucrat::GradeTooHighException &e)
    {
        std::string err(e.what());
        result("Bureaucrat GradeTooHighException message", err == "Grade is too high");
    }
    catch (...)
    {
        result("Bureaucrat GradeTooHighException message", false);
    }

    try
    {
        Bureaucrat invalid("Invalid", 151);
    }
    catch (const Bureaucrat::GradeTooLowException &e)
    {
        std::string err(e.what());
        result("Bureaucrat GradeTooLowException message", err == "Grade is too low");
    }
    catch (...)
    {
        result("Bureaucrat GradeTooLowException message", false);
    }

    try
    {
        Form invalid("Invalid", 0, 50);
    }
    catch (const Form::GradeTooHighException &e)
    {
        std::string err(e.what());
        result("Form GradeTooHighException message", err == "Form grade is too high");
    }
    catch (...)
    {
        result("Form GradeTooHighException message", false);
    }

    try
    {
        Form invalid("Invalid", 151, 50);
    }
    catch (const Form::GradeTooLowException &e)
    {
        std::string err(e.what());
        result("Form GradeTooLowException message", err == "Form grade is too low");
    }
    catch (...)
    {
        result("Form GradeTooLowException message", false);
    }
}

int main()
{
    test_bureaucrat_construction();
    test_bureaucrat_grade_modification();
    test_form_construction();
    test_form_signing();
    test_output_operators();
    test_exception_messages();

    std::cout << "tests passed: " << t_passed << "/" << t_total << "\n";

    return (t_passed == t_total ? 0 : 1);
}