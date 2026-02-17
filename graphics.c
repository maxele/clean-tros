#include "definitions.h"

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

  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      if (!data.current_piece[y][x])
	SDL_SetRenderDrawColor(renderer, 90, 30, 60, 255);
      else
	SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
      rect.x = (data.cx + x) * FIELD_CELLSIZE;
      rect.y = (FIELD_HEIGHT - data.cy + y) * FIELD_CELLSIZE;
      SDL_RenderFillRect(renderer, &rect);
    }
  }

  SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
  for (int y = 0; y < FIELD_HEIGHT; y++) {
    for (int x = 0; x < FIELD_WIDTH; x++) {
      if (!data.field[y][x]) continue;
      rect.x = x * FIELD_CELLSIZE;
      rect.y = (FIELD_HEIGHT - 1 - y) * FIELD_CELLSIZE;
      // printf("%d %d\n", x, y);
      SDL_RenderFillRect(renderer, &rect);
    }
  }

  SDL_RenderPresent(renderer);
}

Uint64 frame_begin;
void begin_frame() {
  frame_begin = SDL_GetTicks();
}

void finish_frame() {
  update_graphics();
  SDL_Delay(frame_begin + 30 - SDL_GetTicks());
}


#define KEY_PRESSED_IN_FRAMES(key, keycode) key = key_states[keycode] ? key + 1 : 0;

void poll_pressed_keys() {
  int len;
  const bool *key_states = SDL_GetKeyboardState(&len);

  KEY_PRESSED_IN_FRAMES(data.keys.up, KEY_UP);
  KEY_PRESSED_IN_FRAMES(data.keys.down, KEY_DOWN);
  KEY_PRESSED_IN_FRAMES(data.keys.left, KEY_LEFT);
  KEY_PRESSED_IN_FRAMES(data.keys.right, KEY_RIGHT);
  KEY_PRESSED_IN_FRAMES(data.keys.quit, KEY_QUIT);

  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_EVENT_QUIT)
      data.keys.quit = true;
  }
}

