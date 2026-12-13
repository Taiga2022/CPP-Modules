NAME = identify
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
SRCS = main.cpp Base.cpp identify.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(NAME)

main.o: identify.hpp Base.hpp
Base.o: Base.hpp
identify.o: identify.hpp Base.hpp A.hpp B.hpp C.hpp

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
