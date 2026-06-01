CFLAGS= -Wall -Wextra $(shell pkg-config --cflags sdl2)
LDFLAGS= $(shell pkg-config --libs sdl2) -lSDL2_ttf
CC = gcc -g
IPATH= -I include
BIN=bin/
OBJ=obj/

OBJETS= obj/main.o obj/grid.o obj/player.o obj/sdl2.o obj/levelgen.o

vpath %.c src
vpath %.h include

$(BIN)main : $(OBJETS)
	mkdir -p bin
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ)main.o : main.c
	mkdir -p obj
	$(CC) $(CFLAGS) -c $< -o $@ $(IPATH)

$(OBJ)%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(IPATH)

clean:
	rm -rf obj bin

doc:
	doxygen Doxyfile

tar:
	tar -cf Salameh_Roy.tar.gz src include level1.txt README.md makefile Doxyfile
