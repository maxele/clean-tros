all: asdf

run: asdf
	./asdf

asdf: main.c graphics.c
	gcc -g -lSDL3 -o asdf ./main.c

debug:
	gcc -g -lSDL3 -o asdf ./main.c
	gdb ./asdf
