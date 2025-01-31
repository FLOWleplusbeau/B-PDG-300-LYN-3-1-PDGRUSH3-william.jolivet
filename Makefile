##
## EPITECH PROJECT, 2025
## rush-03
## File description:
## Makefile
##

TARGET		=	MyGKrellm
CXX			=	g++
CXXFLAGS	=	-Wall -Wextra -Werror -std=c++20 -Wno-unused-but-set-variable
LDFLAGS		=	-lncurses
OBJS		=	${SRCS:.cpp=.o}

SRCS		=	src/main.cpp		src/TimeModule.cpp		\
				src/SystemInfoModule.cpp


${TARGET}: ${OBJS}
	${CXX} ${CXXFLAGS} ${OBJS} -o ${TARGET} ${LDFLAGS}

all: ${TARGET}

clean:
	@rm -fr ${OBJS}

fclean: clean
	@rm -fr ${TARGET}

re: fclean all

.PHONY: all clean fclean re
