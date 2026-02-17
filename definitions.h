#ifndef __DEFINITIONS_H__
#define __DEFINITIONS_H__

#define FIELD_HEIGHT 20
#define FIELD_WIDTH 10
#define FIELD_CELLSIZE 20

#define WINDOW_HEIGHT FIELD_CELLSIZE * FIELD_HEIGHT
#define WINDOW_WIDTH  FIELD_CELLSIZE * FIELD_WIDTH

#define KEY_QUIT	SDL_SCANCODE_ESCAPE
#define KEY_LEFT	SDL_SCANCODE_LEFT
#define KEY_RIGHT	SDL_SCANCODE_RIGHT
#define KEY_UP		SDL_SCANCODE_UP
#define KEY_DOWN	SDL_SCANCODE_DOWN

struct keys_s {
	long unsigned int quit;
	long unsigned int left;
	long unsigned int right;
	long unsigned int up;
	long unsigned int down;
};

struct data_s {
  char field[FIELD_HEIGHT][FIELD_WIDTH];
  char current_piece[4][4];
  int cx, cy;
  struct keys_s keys;
};

#endif // __DEFINITIONS_H__
