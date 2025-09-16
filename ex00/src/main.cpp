#include <cstdint>
#include <functional>
#include <iostream>
#include <sstream>
#include <streambuf>

#include "Bureaucrat.hpp"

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

void test_grade_modification()
{
    std::cout << "\n=== " << "Grade Modification Test ===\n";

    try
    {
        Bureaucrat bureaucrat("test_bureaucrat", 75);
        bureaucrat.increaseGrade(25);
        bureaucrat.decreaseGrade(40);
        result("Bureaucrat grade modification", bureaucrat.getGrade() == 90);
    }
    catch (...)
    {
        result("Bureaucrat grade modification", true);
    }

    try
    {
        Bureaucrat highRanker("HighRanker", 5);
        std::cout << "Initial: " << highRanker << "\n";
        std::cout << "Attempting to increase grade by 10...\n";
        highRanker.increaseGrade(10);
        result("Bureaucrat grade modification too high", false);
    }
    catch (Bureaucrat::GradeTooHighException &e)
    {
        result("Bureaucrat grade modification too high", true);
    }
    catch (...)
    {
        result("Bureaucrat grade modification too high", false);
    }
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
        bool passed = (defaultBur.getName() == "default" && defaultBur.getGrade() == 150);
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
        Bureaucrat invalid("Invalid", 151);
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
        Bureaucrat highest("Highest", 1);
        Bureaucrat lowest("Lowest", 150);
        bool passed = (highest.getGrade() == 1 && lowest.getGrade() == 150);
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
        Bureaucrat bob("Bob", 149);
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
        Bureaucrat top("Top", 1);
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
        Bureaucrat bottom("Bottom", 150);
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

int main()
{
    test_bureaucrat_construction();
    test_bureaucrat_grade_modification();
    std::cout << "tests passed: " << t_passed << "/" << t_total << "\n";

    return (t_passed == t_total ? 0 : 1);
}