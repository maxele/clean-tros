#include <stdio.h>

#include "definitions.h"

struct data_s data;

#include "graphics.c"

bool check_collision(int cx, int cy) {
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      if (data.current_piece[y][x] &&
	  (cx + x >= FIELD_WIDTH || cx + x < 0 || cy - y <= 0 ||
	   data.field[cy - y - 1][cx + x]))
	return true;
    }
  }
  return false;
}

void move_current_horizontal(bool right) {
  int tx = data.cx + right*2 - 1;
  if (!check_collision(tx, data.cy))
    data.cx = tx;
}

void place_current_piece() {
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      if (data.current_piece[y][x])
	data.field[data.cy - y - 1][data.cx + x] = data.current_piece[y][x];
    }
  }
}

void spawn_new_piece() {
  data.cx = 4;
  data.cy = FIELD_HEIGHT;
}

void move_current_drop() {
  int ty = data.cy - 1;
  if (!check_collision(data.cx, ty)) {
    data.cy = ty;
  } else {
    place_current_piece();
    spawn_new_piece();
  }
}

void rotate_current_piece_clockwise() {
  char tmp;
  for (int i = 0; i < 3; i++) {
    tmp = data.current_piece[0][i];
    data.current_piece[0][i] = data.current_piece[3-i][0];
    data.current_piece[3-i][0] = data.current_piece[3][3-i];
    data.current_piece[3][3-i] = data.current_piece[i][3];
    data.current_piece[i][3] = tmp;
  }
  
  tmp = data.current_piece[1][1];
  data.current_piece[1][1] = data.current_piece[2][1];
  data.current_piece[2][1] = data.current_piece[2][2];
  data.current_piece[2][2] = data.current_piece[1][2];
  data.current_piece[1][2] = tmp;

}

void rotate_current_piece() {
  rotate_current_piece_clockwise();
  if (check_collision(data.cx, data.cy)) {
    rotate_current_piece_clockwise();
    rotate_current_piece_clockwise();
    rotate_current_piece_clockwise();
  }
}

int main() {
  initialize_graphics();

  memset(data.field, 0, FIELD_HEIGHT*FIELD_WIDTH*sizeof(char));
  memset(data.current_piece, 0, 4*4*sizeof(char));

  data.current_piece[1][0] = 1;
  data.current_piece[1][1] = 1;
  data.current_piece[1][2] = 1;
  data.current_piece[1][3] = 1;

  data.cy = FIELD_HEIGHT;
  data.cx = 3;

  Uint64 frames = 0;
  while (!data.keys.quit) {
    begin_frame();
	  
    poll_pressed_keys();

    if (data.keys.right == 1)
      move_current_horizontal(1);
    if (data.keys.left == 1)
      move_current_horizontal(0);

    if (data.keys.up == 1)
      rotate_current_piece();
      
    if (data.keys.down || frames % 60 == 0)
      move_current_drop();
    
    finish_frame();
    frames++;
  }

  uninitialize_graphics();
}
