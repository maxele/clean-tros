#include "definitions.h"
#include "logic.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int x; // 4bit
int y; // 5bit
int i; // 3bit
char tmp; // bit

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
	for (y = 0; y < 4; y++) {
		for (x = 0; x < 4; x++) {
			if (data.current_piece[y][x] &&
					(cx + x >= FIELD_WIDTH || cx + x < 0 || cy + y < 0 ||
					 data.field[cy + y][cx + x]))
				return true;
		}
	}
	return false;
}

void try_moving(bool right) {
	if (!check_collision(data.cx + (right ? 1 : -1), data.cy))
		data.cx = data.cx + (right ? 1 : -1);
}

void place_current_piece() {
	for (y = 0; y < 4; y++) {
		for (x = 0; x < 4; x++) {
			if (data.current_piece[y][x])
				data.field[data.cy + y][data.cx + x] = data.current_piece[y][x];
		}
	}
}

bool spawn_new_piece() {
	data.cx = 3;
	data.cy = FIELD_HEIGHT - 4;

	memset(data.current_piece, 0, 4*4*sizeof(char));

	i = data.next_piece_id;
	data.next_piece_id = random()%7;

	for (y = 0; y < 2; y++) {
		for (x = 0; x < 4; x++) {
			data.current_piece[y+1][x] = pieces_source[i][y][x];
		}
	}

	return !check_collision(data.cx, data.cy);
}

bool try_dropping() {
	if (!check_collision(data.cx, data.cy-1)) {
		data.cy -= 1;
		return true;
	} else {
		return false;
	}
}

void break_lines() {
	for (i = 0; i < 4; i++) {
		y = i + data.cy;
		for (x = 0; x < FIELD_WIDTH; x++) {
			if (!data.field[y][x]) goto next_iter;
		}
		for (; y < FIELD_HEIGHT-1; y++) {
			for (int x = 0; x < FIELD_WIDTH; x++) {
				data.field[y][x] = data.field[y+1][x];
			}
		}
		i -= 1;
		data.cy -= 1;
		data.lines++;
next_iter:
	}
}

void rotate_active() {
	char tmp; // 1bit
	int i; // 2bit
	for (i = 0; i < 3; i++) {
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
