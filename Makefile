CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra
PKG_CONFIG ?= pkg-config
SFML_PREFIX ?= $(shell command -v brew >/dev/null 2>&1 && brew --prefix --installed sfml@2 2>/dev/null)

# Prefer an explicit SFML 2 prefix, then pkg-config, then the system paths.
ifneq ($(strip $(SFML_PREFIX)),)
SFML_CFLAGS := -isystem "$(SFML_PREFIX)/include"
SFML_LIBS := -L"$(SFML_PREFIX)/lib" -lsfml-graphics -lsfml-window -lsfml-system
ifneq ($(filter Darwin Linux,$(shell uname -s)),)
SFML_LIBS += -Wl,-rpath,"$(abspath $(SFML_PREFIX))/lib"
endif
else ifeq ($(shell $(PKG_CONFIG) --modversion sfml-graphics 2>/dev/null | cut -d. -f1),2)
SFML_CFLAGS := $(shell $(PKG_CONFIG) --cflags sfml-graphics)
SFML_LIBS := $(shell $(PKG_CONFIG) --libs sfml-graphics sfml-window sfml-system)
else
SFML_LIBS := -lsfml-graphics -lsfml-window -lsfml-system
endif

.PHONY: all run test clean
all: minesweeper

minesweeper: main.cpp MinesweeperGame.h LeaderBoardWindow.h WelcomeWindow.h Makefile
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SFML_CFLAGS) main.cpp -o $@ $(LDFLAGS) $(SFML_LIBS) $(LDLIBS)

run: minesweeper
	./minesweeper

board_test: tests/board_test.cpp MinesweeperGame.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/board_test.cpp -o $@ $(LDFLAGS)

test: board_test
	./board_test

clean:
	$(RM) minesweeper board_test
