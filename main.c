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

		int yoff = 2;
		int xoff = 10;
		for (int y = 0; y < GRAPHICS_HEIGHT; y++) {
			for (int x = 0; x < GRAPHICS_WIDTH; x++) {
				char r = 0;
				char g = 0;
				char b = 0;

				// In the field-area
				if ((y >= yoff && y < yoff + FIELD_HEIGHT) &&
						(x >= xoff && x < xoff + FIELD_WIDTH)) {
					int localx = x-xoff;
					int localy = FIELD_HEIGHT - (y-yoff) - 1;
					b = 2;
					if (data.field[localy][localx])
						r = 2;
					if ((localy >= data.cy && localy < data.cy+4) &&
							(localx >= data.cx && localx < data.cx+4) &&
							(data.current_piece[localy-data.cy][localx-data.cx]))
						g = 2;
				}

				// In the next-piece area
				if ((y >= yoff + 2 && y < yoff + 6) &&
						(x >= xoff + FIELD_WIDTH + 2) &&
						(x < xoff + FIELD_WIDTH + 6)) {
					b = 2;
					int localx = x-xoff-2-FIELD_WIDTH;
					int localy = !(y-yoff-3);
					if (y >= yoff + 3 && y < yoff + 5 &&
							pieces_source[(int)data.next_piece_id][localy][localx])
						g = 2;
				}

				send_pixel(r, g, b);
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
