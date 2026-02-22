#include "definitions.h"
#include "logic.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>


bool pieces_source[7][2][4] = {
	{{0, 0, 0, 0},
		{1, 1, 1, 1}},
	{{1, 0, 0, 0},
		{1, 1, 1, 0}},
	{{0, 1, 0, 0},
		{1, 1, 1, 0}},
	{{0, 0, 1, 0},
		{1, 1, 1, 0}},
	{{0, 1, 1, 0},
		{0, 1, 1, 0}},
	{{0, 1, 1, 0},
		{1, 1, 0, 0}},
	{{1, 1, 0, 0},
		{0, 1, 1, 0}},
};


bool check_collision(int cx, int cy) {
	for (int y = 0; y < 4; y++) {
		for (int x = 0; x < 4; x++) {
			if (data.current_piece[y][x] &&
					(cx + x >= FIELD_WIDTH || cx + x < 0 || cy + y < 0 ||
					 data.field[cy + y][cx + x]))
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
				data.field[data.cy + y][data.cx + x] = data.current_piece[y][x];
		}
	}
}

bool spawn_new_piece() {
	data.cx = 3;
	data.cy = FIELD_HEIGHT - 4;

	memset(data.current_piece, 0, 4*4*sizeof(char));

	int new_piece_id = data.next_piece_id;
	data.next_piece_id = random()%7;

	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 4; j++) {
			data.current_piece[i+1][j] = pieces_source[new_piece_id][i][j];
		}
	}

	return !check_collision(data.cx, data.cy);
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

void break_lines() {
	for (int y = data.cy; y < data.cy + 4; y++) {
		if (y < 0) goto next_iter;
		for (int x = 0; x < FIELD_WIDTH; x++) {
			if (!data.field[y][x]) goto next_iter;
		}
		for (int i = y; i < FIELD_HEIGHT-1; i++) {
			for (int x = 0; x < FIELD_WIDTH; x++) {
				data.field[i][x] = data.field[i+1][x];
			}
		}
		y -= 1;
		data.cy -= 1;
		data.lines++;
next_iter:
	}
}

void rotate_active() {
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

void try_clockwise() {
	rotate_active();
	rotate_active();
	rotate_active();
	if (check_collision(data.cx, data.cy)) {
		rotate_active();
	}
}

void try_counterclockwise() {
	rotate_active();
	if (check_collision(data.cx, data.cy)) {
		rotate_active();
		rotate_active();
		rotate_active();
	}
}
