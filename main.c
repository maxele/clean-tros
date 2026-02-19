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

		if (data.keys.right == 1)
			try_moving(1);
		if (data.keys.left == 1)
			try_moving(0);

		if (data.keys.up == 1)
			try_rotating();

		if (data.keys.down || frames % 60 == 0) {
			if (!try_dropping()) {
				place_current_piece();
				for (int y = data.cy - 4; y < data.cy; y++) {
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
					finish_frame();
					begin_frame();
					finish_frame();
					begin_frame();
					finish_frame();
					begin_frame();
next_iter:
				}
				spawn_new_piece();
			}
		}

		finish_frame();
		frames++;
	}

	uninitialize_graphics();
}
