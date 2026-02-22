#include "definitions.h"
#include "graphics.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>


SDL_Window* window;
SDL_Renderer* renderer;
Uint64 frame_begin;

void initialize_graphics() {
	SDL_Init(SDL_INIT_VIDEO);
	window = SDL_CreateWindow("TRUS", GRAPHICS_WINWIDTH * GRAPHICS_PIXELSIZE, GRAPHICS_WINHEIGHT * GRAPHICS_PIXELSIZE, 0);
	renderer = SDL_CreateRenderer(window, 0);
}

void uninitialize_graphics() {
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void finish_frame() {
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);

	int field_offset_x = 8 * FIELD_CELLSIZE;
	int field_offset_y = 2 * FIELD_CELLSIZE;

	SDL_FRect rect = {field_offset_x, field_offset_y, FIELD_CELLSIZE * FIELD_WIDTH, FIELD_CELLSIZE * FIELD_HEIGHT};
	SDL_SetRenderDrawColor(renderer, 64, 64, 64, 255);
	SDL_RenderFillRect(renderer, &rect);

	rect.w = FIELD_CELLSIZE;
	rect.h = FIELD_CELLSIZE;
	
	SDL_SetRenderDrawColor(renderer, 128, 128, 64, 255);
	for (int y = 0; y < 4; y++) {
		for (int x = 0; x < 4; x++) {
			if (!data.current_piece[y][x]) continue;
			rect.x = (data.cx + x) * FIELD_CELLSIZE + field_offset_x;
			rect.y = (FIELD_HEIGHT - data.cy - y - 1) * FIELD_CELLSIZE + field_offset_y;
			SDL_RenderFillRect(renderer, &rect);
		}
	}
	for (int y = 0; y < 2; y++) {
		for (int x = 0; x < 4; x++) {
			if (!pieces_source[(int)data.next_piece_id][y][x]) continue;
			rect.x = (x + FIELD_WIDTH + 3) * FIELD_CELLSIZE + field_offset_x;
			rect.y = (-y + 4) * FIELD_CELLSIZE + field_offset_y;
			SDL_RenderFillRect(renderer, &rect);
		}
	}

	int a = data.lines;
	int b = 682;
	for (int y = 0; y < 10; y++) {
		if ((a >> y & 1) == 0) continue;
		rect.x = (FIELD_WIDTH + 3) * FIELD_CELLSIZE + field_offset_x;
		rect.y = (9-y + 8) * FIELD_CELLSIZE + field_offset_y;
		SDL_RenderFillRect(renderer, &rect);
	}

	for (int y = 0; y < 10; y++) {
		if ((b >> y & 1) == 0) continue;
		rect.x = (FIELD_WIDTH + 6) * FIELD_CELLSIZE + field_offset_x;
		rect.y = (9-y + 8) * FIELD_CELLSIZE + field_offset_y;
		SDL_RenderFillRect(renderer, &rect);
	}

	SDL_SetRenderDrawColor(renderer, 64, 128, 128, 255);
	for (int y = 0; y < FIELD_HEIGHT; y++) {
		for (int x = 0; x < FIELD_WIDTH; x++) {
			if (!data.field[y][x]) continue;
			rect.x = (x) * FIELD_CELLSIZE + field_offset_x;
			rect.y = (FIELD_HEIGHT - 1 - y) * FIELD_CELLSIZE + field_offset_y;
			// printf("%d %d\n", x, y);
			SDL_RenderFillRect(renderer, &rect);
		}
	}

	SDL_RenderPresent(renderer);
	SDL_Delay(frame_begin + 30 - SDL_GetTicks());
}

void begin_frame() {
	frame_begin = SDL_GetTicks();
	int len;
	const bool *key_states = SDL_GetKeyboardState(&len);

	KEY_PRESSED_IN_FRAMES(data.keys.quit, KEY_QUIT);
	KEY_PRESSED_IN_FRAMES(data.keys.left, KEY_LEFT);
	KEY_PRESSED_IN_FRAMES(data.keys.right, KEY_RIGHT);
	KEY_PRESSED_IN_FRAMES(data.keys.down, KEY_DOWN);
	KEY_PRESSED_IN_FRAMES(data.keys.clockwise, KEY_CLOCKWISE);
	KEY_PRESSED_IN_FRAMES(data.keys.counterclockwise, KEY_COUNTERCLOCKWISE);

	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT)
			data.keys.quit = true;
	}
}

