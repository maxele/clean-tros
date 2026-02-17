all: asdf

run: asdf
	./asdf

asdf: main.c graphics.c logic.c
	gcc -lSDL3 -o asdf ./main.c ./graphics.c ./logic.c
