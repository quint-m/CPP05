NAME		= intern

CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++11 -MMD -MP -fsanitize=address

SRCDIR		= src
OBJDIR		= obj

SOURCES		= $(SRCDIR)/main.cpp \
			  $(SRCDIR)/Bureaucrat.cpp \
			  $(SRCDIR)/AForm.cpp \
			  $(SRCDIR)/ShrubberyCreationForm.cpp \
			  $(SRCDIR)/RobotomyRequestForm.cpp \
			  $(SRCDIR)/PresidentialPardonForm.cpp \
			  $(SRCDIR)/Intern.cpp


OBJECTS		= $(addprefix $(OBJDIR)/, $(notdir $(SOURCES:.cpp=.o)))
DEPS		= $(OBJECTS:.o=.d)

GREEN		= \033[0;32m
RED			= \033[0;31m
YELLOW		= \033[0;33m
NC			= \033[0m

all: $(NAME)

$(NAME): $(OBJECTS)
	@printf "$(YELLOW)Linking $(NAME)...$(NC)\n"
	@$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(NAME)
	@printf "$(GREEN)$(NAME) created successfully!$(NC)\n"

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(OBJDIR)
	@printf "$(YELLOW)Compiling $<...$(NC)\r"
	@$(CXX) $(CXXFLAGS) -c $< -o $@


clean:
	@printf "$(RED)Removing object files...$(NC)\n"
	@rm -rf $(OBJDIR)

fclean: clean
	@printf "$(RED)Removing $(NAME)...$(NC)\n"
	@rm -f $(NAME)

re: fclean all

run: $(NAME)
	@printf "$(GREEN)Running $(NAME)...$(NC)\n"
	@./$(NAME)

debug: CXXFLAGS += -g -DDEBUG
debug: re

valgrind: $(NAME)
	@printf "$(YELLOW)Running valgrind...$(NC)\n"
	@valgrind --leak-check=full --show-leak-kinds=all ./$(NAME)

help:
	@echo "Available targets:"
	@echo "  all      - Build the program (default)"
	@echo "  clean    - Remove object files"
	@echo "  fclean   - Remove object files and executable"
	@echo "  re       - Rebuild everything"
	@echo "  run      - Build and run the program"
	@echo "  debug    - Build with debug flags"
	@echo "  valgrind - Run with valgrind (memory leak check)"
	@echo "  help     - Show this help message"

# Declare phony targets
.PHONY: all clean fclean re run debug valgrind help

-include $(DEPS)