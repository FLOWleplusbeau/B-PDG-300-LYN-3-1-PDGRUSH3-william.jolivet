##
## EPITECH PROJECT, 2025
## rush-03
## File description:
## Makefile
##

CXX    		=	g++
CXXFLAGS	=	-Wall -Wextra -Werror -std=c++17
INCLUDES	=	-I./include

NAME  	 	=	MyGKrellm

SRC_DIR		=	src
OBJ_DIR		=	obj

LIBS		=	-lsfml-graphics -lsfml-window -lsfml-system \
				-lncurses -lpanel -lcriterion

ifeq ($(shell uname -s),Darwin)
    LIBS    += -framework CoreFoundation -framework IOKit
endif

SRCS	=	main.cpp \
			Core.cpp \
			modules/AModule.cpp \
			modules/SystemInfo.cpp \
			modules/CPUModule.cpp \
			modules/RAMModule.cpp \
			modules/NetworkModule.cpp \
			modules/DateTimeModule.cpp \
			modules/TemperatureModule.cpp \
			modules/SoundModule.cpp \
			modules/BatteryModule.cpp \
			displays/NCursesDisplay.cpp \
			displays/SFMLDisplay.cpp \
			displays/AGraphics.cpp \
			displays/ncurses/ColorManager.cpp \
			displays/ncurses/WindowManager.cpp \
			displays/ncurses/AxisGraph.cpp \
			displays/ncurses/LineGraph.cpp \
			displays/sfml/SFMLAxisGraph.cpp \
			displays/sfml/SFMLLineGraph.cpp \
			utils/CPUUtils.cpp

OBJS	=	$(addprefix $(OBJ_DIR)/, $(SRCS:.cpp=.o))

DEPS	=	$(shell find include -name '*.hpp')

DIRS	=	$(sort $(dir $(OBJS)))
$(shell mkdir -p $(DIRS))

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(OBJS) -o $(NAME) $(LIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(DEPS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) -r $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)

re:
	@make fclean && make

.PHONY: all clean fclean re
