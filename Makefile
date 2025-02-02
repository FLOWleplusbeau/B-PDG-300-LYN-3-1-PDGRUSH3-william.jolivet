##
## EPITECH PROJECT, 2025
## rush-03
## File description:
## Makefile
##

TARGET		=	MyGKrellm
CXX			=	g++
CXXFLAGS    =  -Wall -Wextra -Werror -std=c++17 -I./include

SRC_DIR = src
OBJ_DIR = obj
LIBS = -lsfml-graphics -lsfml-window -lsfml-system -lncurses -lpanel -lcriterion

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	LIBS += -framework CoreFoundation -framework IOKit
endif

SRC			=	src/main.cpp 							\
				src/Core.cpp 							\
				src/modules/AModule.cpp 				\
				src/modules/SystemInfo.cpp 				\
				src/modules/CPUModule.cpp 				\
				src/modules/RAMModule.cpp 				\
				src/modules/NetworkModule.cpp			\
				src/modules/DateTimeModule.cpp			\
				src/modules/TemperatureModule.cpp		\
				src/modules/SoundModule.cpp				\
				src/displays/NCursesDisplay.cpp			\
				src/displays/SFMLDisplay.cpp			\
				src/displays/Chart.cpp					\
				src/displays/ncurses/ChartDrawer.cpp	\
				src/displays/ncurses/ColorManager.cpp	\
				src/displays/ncurses/WindowManager.cpp	\
				src/utils/CPUUtils.cpp					\
				src/modules/BatteryModule.cpp 			\
				src/displays/AGraphics.cpp				\
				src/displays/ncurses/AxisGraph.cpp		\
				src/displays/ncurses/LineGraph.cpp		\
				src/displays/sfml/SFMLAxisGraph.cpp		\
				src/displays/sfml/SFMLLineGraph.cpp		\


OBJ = $(SRC:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

DEPS = $(wildcard include/*.hpp) $(wildcard include/*/*.hpp) $(wildcard include/*/*/*.hpp)

$(shell mkdir -p $(OBJ_DIR) $(OBJ_DIR)/modules $(OBJ_DIR)/displays $(OBJ_DIR)/displays/sfml $(OBJ_DIR)/displays/ncurses $(OBJ_DIR)/utils)

all: ${TARGET}

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(CXXFLAGS) $(LIBS)


$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(DEPS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJ_DIR)

fclean:	clean
	@rm -f $(TARGET)

re:
	@make fclean && make

.PHONY: all clean fclean re
