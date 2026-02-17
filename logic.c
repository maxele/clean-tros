#include "definitions.h"
#include "logic.h"

#include <stdlib.h>
#include <string.h>


extern struct data_s data;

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

void try_moving(bool right) {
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
  data.cx = 3;
  data.cy = FIELD_HEIGHT;

  memset(data.current_piece, 0, 4*4*sizeof(char));

  int new_piece_id = random()%7;

  switch (new_piece_id) {
  case 0: // I
    data.current_piece[2][0] = 1;
    data.current_piece[2][1] = 1;
    data.current_piece[2][2] = 1;
    data.current_piece[2][3] = 1;
    break;
  case 1: // T
    data.current_piece[2][0] = 1;
    data.current_piece[2][1] = 1;
    data.current_piece[2][2] = 1;
    data.current_piece[1][1] = 1;
    break;
  case 2: // Z
    data.current_piece[1][0] = 1;
    data.current_piece[1][1] = 1;
    data.current_piece[2][1] = 1;
    data.current_piece[2][2] = 1;
    break;
  case 3: // S
    data.current_piece[2][0] = 1;
    data.current_piece[2][1] = 1;
    data.current_piece[1][1] = 1;
    data.current_piece[1][2] = 1;
    break;
  case 4: // L
    data.current_piece[2][0] = 1;
    data.current_piece[2][1] = 1;
    data.current_piece[2][2] = 1;
    data.current_piece[1][2] = 1;
    break;
  case 5: // J
    data.current_piece[2][0] = 1;
    data.current_piece[2][1] = 1;
    data.current_piece[2][2] = 1;
    data.current_piece[1][0] = 1;
    break;
  case 6: // O
    data.current_piece[1][1] = 1;
    data.current_piece[1][2] = 1;
    data.current_piece[2][1] = 1;
    data.current_piece[2][2] = 1;

  }
}

bool try_dropping() {
  int ty = data.cy - 1;
  if (!check_collision(data.cx, ty)) {
    data.cy = ty;
    return true;
  } else {
    return false;
  }
}

void rotate_clockwise() {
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

void try_rotating() {
  rotate_clockwise();
  if (check_collision(data.cx, data.cy)) {
    rotate_clockwise();
    rotate_clockwise();
    rotate_clockwise();
  }
}
