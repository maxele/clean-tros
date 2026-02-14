#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>

SDL_Window* window;
SDL_Renderer* renderer;

void initialize_graphics() {
	SDL_Init(SDL_INIT_VIDEO);
	window = SDL_CreateWindow("TRUS", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
	renderer = SDL_CreateRenderer(window, 0);
}

void uninitialize_graphics() {
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void update_graphics() {
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);

	SDL_FRect rect = {0, 0, FIELD_CELLSIZE, FIELD_CELLSIZE};
	SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
	for (int y = 0; y < FIELD_HEIGHT; y++) {
		for (int x = 0; x < FIELD_WIDTH; x++) {
			if (!field[y][x]) continue;
			rect.x = x * FIELD_CELLSIZE;
			rect.y = y * FIELD_CELLSIZE;
			// printf("%d %d\n", x, y);
			SDL_RenderFillRect(renderer, &rect);
		}
	}

	SDL_RenderPresent(renderer);
}
