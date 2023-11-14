##
## EPITECH PROJECT, 2023
## B-AIA-500-TLS-5-1-gomoku-julien.vignau-espine
## File description:
## Makefile
##

SRCS := board.cpp main.cpp threat.cpp

OBJS := $(SRCS:.cpp=.o)

TARGET := pbrain-gomoku-ai

$(TARGET): $(OBJS)
	g++ -o $@ $^

%.o: %.cpp
	g++ -c -o $@ $<

clean:
	rm -f $(TARGET)

fclean: clean
	rm -f $(OBJS)

re: fclean all
