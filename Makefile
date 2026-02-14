all:
	gcc -lSDL3 -o asdf ./main.c
	./asdf

debug:
	gcc -g -lSDL3 -o asdf ./main.c
	gdb ./asdf
