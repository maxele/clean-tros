#include "definitions.h"
#include "graphics.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>

#include <stdio.h>

SDL_Window* window;
SDL_Renderer* renderer;
Uint64 frame_begin;

int graphics_y;
int graphics_x;

void initialize_graphics() {
	SDL_Init(SDL_INIT_VIDEO);
	window = SDL_CreateWindow("TRUS", GRAPHICS_WIDTH * GRAPHICS_PIXELSIZE, GRAPHICS_HEIGHT * GRAPHICS_PIXELSIZE, 0);
	renderer = SDL_CreateRenderer(window, 0);
}

void uninitialize_graphics() {
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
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

	graphics_y = 0;
	graphics_x = 0;

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderClear(renderer);
}

void send_pixel(char r, char g, char b) {
	if (graphics_y == VIRTUAL_HEIGHT) {
		printf("Too many pixels have been sent! (%dx%d)\n", VIRTUAL_WIDTH, VIRTUAL_HEIGHT);
		return;
	}

	SDL_FRect rect = {
		graphics_x * FIELD_CELLSIZE,
		graphics_y * FIELD_CELLSIZE,
		FIELD_CELLSIZE,
		FIELD_CELLSIZE
	};

	SDL_SetRenderDrawColor(renderer, r*85, g*85, b*85, 255);
	SDL_RenderFillRect(renderer, &rect);

	graphics_x++;
	if (graphics_x == VIRTUAL_WIDTH) {
		graphics_x = 0;
		graphics_y++;
	}
}

void finish_frame() {
	SDL_RenderPresent(renderer);
	Uint64 frame_end = SDL_GetTicks();
	if (frame_end < frame_begin + 30)
		SDL_Delay(frame_begin + 30 - frame_end);
	else
		printf("Frametime surpassed by %ld\n", frame_end - (frame_begin + 30));
}

