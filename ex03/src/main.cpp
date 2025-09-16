#include "Bureaucrat.hpp"
#include "Intern.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include <functional>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

// ANSI color codes
#define RESET "\033[0m"
#define GREEN "\033[1;32m"
#define RED "\033[1;31m"

static int t_passed = 0;
static int t_total = 0;

bool fileExists(const std::string &file)
{
    struct stat buf;
    return (stat(file.c_str(), &buf) == 0);
}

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
}

void test_shrubbery_form()
{
    std::cout << "\n=== Testing Shrubbery Form ===\n";

    Bureaucrat high("High", Bureaucrat::HIGH_GRADE);
    Bureaucrat low("Low", Bureaucrat::LOW_GRADE);

    ShrubberyCreationForm shrubberyForm("tree");

    std::string output = capture([&low, &shrubberyForm]() { low.executeForm(shrubberyForm); });
    result("SHRUBBY can't execute when form is not signed", output.find("failed to execute form") != std::string::npos);

    output = capture([&low, &shrubberyForm]() { low.signForm(shrubberyForm); });
    result("SHRUBBY can't sign when grade is too low", output.find("couldn't sign") != std::string::npos);

    output = capture([&high, &shrubberyForm]() { high.signForm(shrubberyForm); });
    result("SHRUBBY can sign when grade is high enough", output.find(high.getName() + " signed") != std::string::npos);

    output = capture([&low, &shrubberyForm]() { low.executeForm(shrubberyForm); });
    result("SHRUBBY can't execute when grade is too low", output.find("failed to execute form") != std::string::npos);

    output = capture([&high, &shrubberyForm]() { high.executeForm(shrubberyForm); });
    result("SHRUBBY can execute when grade is high enough",
           output.find(high.getName() + " executed") != std::string::npos);

    result("SHRUBBY creates correct target file", fileExists("tree_shrubbery"));
}

void test_robotomy_form()
{
    std::cout << "\n=== Testing Robotomy Form ===\n";

    Bureaucrat high("High", Bureaucrat::HIGH_GRADE);
    Bureaucrat low("Low", Bureaucrat::LOW_GRADE);

    RobotomyRequestForm robotForm("bob");
    std::string output = capture([&low, &robotForm]() { low.executeForm(robotForm); });
    result("ROBOT can't execute when form is not signed", output.find("failed to execute form") != std::string::npos);

    output = capture([&low, &robotForm]() { low.signForm(robotForm); });
    result("ROBOT can't sign when grade is too low", output.find("couldn't sign") != std::string::npos);

    output = capture([&high, &robotForm]() { high.signForm(robotForm); });
    result("ROBOT can sign when grade is high enough", output.find(high.getName() + " signed") != std::string::npos);

    output = capture([&low, &robotForm]() { low.executeForm(robotForm); });
    result("ROBOT can't execute when grade is too low", output.find("failed to execute form") != std::string::npos);

    output = capture([&high, &robotForm]() { high.executeForm(robotForm); });
    result("ROBOT can execute when grade is high enough",
           output.find(high.getName() + " executed") != std::string::npos);

    std::string first = capture([&high, &robotForm]() { high.executeForm(robotForm); });
    std::string second = capture([&high, &robotForm]() { high.executeForm(robotForm); });

    result("ROBOT can robotomize", first.find("has been successfully robotomized") != std::string::npos ||
                                       second.find("has been successfully robotomized") != std::string::npos);
}

void test_presidential_form()
{
    std::cout << "\n=== Testing Presidential Form ===\n";

    Bureaucrat high("High", Bureaucrat::HIGH_GRADE);
    Bureaucrat low("Low", Bureaucrat::LOW_GRADE);

    PresidentialPardonForm presidentialForm("peter");

    std::string output = capture([&low, &presidentialForm]() { low.executeForm(presidentialForm); });
    result("PRESIDENTIAL can't execute when form is not signed",
           output.find("failed to execute form") != std::string::npos);

    output = capture([&low, &presidentialForm]() { low.signForm(presidentialForm); });
    result("PRESIDENTIAL can't sign when grade is too low", output.find("couldn't sign") != std::string::npos);

    output = capture([&high, &presidentialForm]() { high.signForm(presidentialForm); });
    result("PRESIDENTIAL can sign when grade is high enough",
           output.find(high.getName() + " signed") != std::string::npos);

    output = capture([&low, &presidentialForm]() { low.executeForm(presidentialForm); });
    result("PRESIDENTIAL can't execute when grade is too low",
           output.find("failed to execute form") != std::string::npos);

    output = capture([&high, &presidentialForm]() { high.executeForm(presidentialForm); });
    result("PRESIDENTIAL can execute when grade is high enough",
           output.find("you have been pardoned by Zaphod Beeblebrox") != std::string::npos);
}

void test_intern()
{
    Intern intern;
    AForm *form = nullptr;

    std::string output = capture([&intern, &form]() -> void { form = intern.makeForm("robotomy request", "Bob"); });
    result("Intern can make form when found", form != nullptr);
    result("stdout receives success message: " + output, output.find("Intern creates") != std::string::npos);
    delete form;

    output = capture([&intern, &form]() -> void { form = intern.makeForm("blalala request", "Bob"); });
    result("Intern cannot make form that doesn't exist", form == nullptr);
    result("stdout receives explicit error message: " + output, output.find("Intern failed") != std::string::npos);
    delete form;
}

int main()
{
    test_bureaucrat_construction();
    test_bureaucrat_grade_modification();
    test_output_operators();
    test_exception_messages();
    test_shrubbery_form();
    test_robotomy_form();
    test_presidential_form();
    test_intern();
    std::cout << "tests passed: " << t_passed << "/" << t_total << "\n";
}