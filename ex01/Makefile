NAME = 01

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror

OBJDIR = obj

SRC = 	main.cpp\
		RPN.cpp\
		
OBJ = $(OBJDIR)/main.o $(OBJDIR)/RPN.o

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(OBJ) -o $(NAME)

$(OBJDIR)/main.o: main.cpp 
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c main.cpp -o $(OBJDIR)/main.o

$(OBJDIR)/RPN.o: RPN.cpp 
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c RPN.cpp -o $(OBJDIR)/RPN.o

clean:
	rm -rf $(OBJDIR) $(NAME)

fclean: clean

re: fclean all

.PHONY: all clean fclean re
