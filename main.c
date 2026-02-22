#include "definitions.h"
#include "logic.h"
#include "graphics.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

struct data_s data;

int main() {
	srandom(time(NULL));
	initialize_graphics();

	memset(data.field, 0, FIELD_HEIGHT*FIELD_WIDTH*sizeof(char));
	data.next_piece_id = random()%7;
	data.lines = 0;

	spawn_new_piece();

	long unsigned int frames = 0;
	while (!data.keys.quit) {
		begin_frame();

		if (data.keys.right == 1 || (data.keys.right > 0 && data.keys.right % 5 == 0))
			try_moving(1);
		if (data.keys.left == 1 || (data.keys.left > 0 && data.keys.left % 5 == 0))
			try_moving(0);

		if (data.keys.clockwise == 1)
			try_clockwise();

		if (data.keys.counterclockwise == 1)
			try_counterclockwise();

		if (data.keys.down || frames % 60 == 0) {
			if (!try_dropping()) {
				place_current_piece();
				break_lines();
				if (!spawn_new_piece()) {
					break;
				}
			}
		}

		finish_frame();
		frames++;
	}

	printf("GameOver!\n");
	while (!data.keys.quit) {
		finish_frame();
		begin_frame();
	}

	uninitialize_graphics();
}
