all: minesweeper

minesweeper: main.cpp
	env -u CPATH -u CPLUS_INCLUDE_PATH -u CPPFLAGS -u LDFLAGS -u LIBRARY_PATH \
	g++ -std=c++17 -Wall -Wextra \
	-I/opt/homebrew/opt/sfml@2/include \
	main.cpp -o minesweeper \
	-L/opt/homebrew/opt/sfml@2/lib \
	-lsfml-graphics -lsfml-window -lsfml-system

run: minesweeper
	./minesweeper

clean:
	rm -f minesweeper
