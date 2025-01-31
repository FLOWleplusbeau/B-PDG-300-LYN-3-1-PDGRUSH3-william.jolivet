##
## EPITECH PROJECT, 2025
## rush-03
## File description:
## Makefile
##

TARGET		=	MyGKrellm
CXX			=	g++
CXXFLAGS	=	-Wall -Wextra -Werror
OBJS		=	${SRCS:.cpp=.o}

SRCS		=	src/main.cpp


${TARGET}: ${OBJS}
	${CXX} ${CXXFLAGS} ${OBJS} -o ${TARGET}

all: ${TARGET}

clean:
	@rm -fr ${OBJS}

fclean: clean
	@rm -fr ${TARGET}

re: fclean all

.PHONY: all clean fclean re
