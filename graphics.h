#ifndef __GRPAPHICS_H__
#define __GRPAPHICS_H__

#define KEY_PRESSED_IN_FRAMES(key, keycode) key = key_states[keycode] ? key + 1 : 0;

void initialize_graphics();
void uninitialize_graphics();

void begin_frame();
void finish_frame();

void send_pixel(char r, char g, char b);

#endif // __GRPAPHICS_H__
