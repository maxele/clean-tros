#include "definitions.h"
#include "logic.h"
#include "graphics.h"

#include <stdio.h>
#include <string.h>

struct data_s data;

int main() {
  initialize_graphics();

  memset(data.field, 0, FIELD_HEIGHT*FIELD_WIDTH*sizeof(char));

  spawn_new_piece();

  long unsigned int frames = 0;
  while (!data.keys.quit) {
    begin_frame();
	  
    get_pressed_keys();

    if (data.keys.right == 1)
      try_moving(1);
    if (data.keys.left == 1)
      try_moving(0);

    if (data.keys.up == 1)
      try_rotating();
      
    if (data.keys.down || frames % 60 == 0) {
      if (!try_dropping()) {
	place_current_piece();
	spawn_new_piece();
      }
    }
    
    finish_frame();
    frames++;
  }

  uninitialize_graphics();
}
