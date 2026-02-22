#ifndef __LOGIC_H__
#define __LOGIC_H__

bool check_collision(int cx, int cy);

bool try_dropping();
void try_moving(bool right);
void try_clockwise();
void try_counterclockwise();

void break_lines();
void rotate_active();
void place_current_piece();
bool spawn_new_piece();

#endif // __LOGIC_H__
