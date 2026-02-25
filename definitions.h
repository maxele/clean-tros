#ifndef __DEFINITIONS_H__
#define __DEFINITIONS_H__

#define GRAPHICS_WIDTH 640
#define GRAPHICS_HEIGHT 480
#define GRAPHICS_PIXELSIZE 2

#define FIELD_HEIGHT 20
#define FIELD_WIDTH 10
#define FIELD_CELLSIZE 20 * GRAPHICS_PIXELSIZE

#define VIRTUAL_HEIGHT (GRAPHICS_HEIGHT / FIELD_CELLSIZE / GRAPHICS_PIXELSIZE)
#define VIRTUAL_WIDTH (GRAPHICS_WIDTH / FIELD_CELLSIZE / GRAPHICS_PIXELSIZE)


#define KEY_QUIT	SDL_SCANCODE_ESCAPE
#define KEY_LEFT	SDL_SCANCODE_LEFT
#define KEY_RIGHT	SDL_SCANCODE_RIGHT
#define KEY_DOWN	SDL_SCANCODE_DOWN
#define KEY_CLOCKWISE	SDL_SCANCODE_UP
#define KEY_COUNTERCLOCKWISE	SDL_SCANCODE_C

extern struct data_s data;
extern bool pieces_source[7][2][4];

struct keys_s {
	long unsigned int quit;
	long unsigned int left;
	long unsigned int right;
	long unsigned int down;
	long unsigned int clockwise;
	long unsigned int counterclockwise;
};

struct data_s {
  char field[FIELD_HEIGHT][FIELD_WIDTH];
  char current_piece[4][4];
  int cx, cy;
  struct keys_s keys;
  char next_piece_id;
  long unsigned int lines;
};

#endif // __DEFINITIONS_H__
