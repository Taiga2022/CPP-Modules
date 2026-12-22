NAME = exercise
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

all: $(NAME)

$(NAME): main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

main.o: main.cpp $(wildcard *.hpp)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f main.o

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
