#include <stdio.h>

#define FIELD_HEIGHT 20
#define FIELD_WIDTH 10
#define FIELD_CELLSIZE 20

#define WINDOW_HEIGHT FIELD_CELLSIZE * FIELD_HEIGHT
#define WINDOW_WIDTH  FIELD_CELLSIZE * FIELD_WIDTH

char field[FIELD_HEIGHT][FIELD_WIDTH];

#include "graphics.c"

void clear_field() {
	memset(field, 0, FIELD_HEIGHT*FIELD_WIDTH*sizeof(char));
}

int main() {
	initialize_graphics();

	clear_field();
	field[0][0] = 1;
	field[0][2] = 1;

	SDL_Event event;
	bool game_is_running = true;
	while (game_is_running) {
		Uint64 frame_begin = SDL_GetTicks();

		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT)
				game_is_running = false;
			else if (event.type != SDL_EVENT_KEY_DOWN) continue;

			if (event.key.key == SDLK_ESCAPE)
				game_is_running = false;
		}

		SDL_Delay(frame_begin + 30 - SDL_GetTicks());

		update_graphics();
	}

	uninitialize_graphics();
}
