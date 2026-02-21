#ifndef __GRPAPHICS_H__
#define __GRPAPHICS_H__

#define GRAPHICS_PIXELSIZE 1

#define KEY_PRESSED_IN_FRAMES(key, keycode) key = key_states[keycode] ? key + 1 : 0;

void initialize_graphics();
void uninitialize_graphics();

void render_frame();

void begin_frame();
void finish_frame();

void get_pressed_keys();

#endif // __GRPAPHICS_H__
