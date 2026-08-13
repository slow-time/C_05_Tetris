#ifndef TETRIS_H
#define TETRIS_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "../../gui/cli/front.h"

typedef struct GameInfo_t {
  int field[20][10];
  int next[5][5];
  int current[5][5];
  int score;
  int high_score;
  int level;
  int speed;
  int x_figure;
  int y_figure;
  int color;
  int color_next;
  bool game_over;
} GameInfo_t;

bool check_hold(int ch);
void delete_line(GameInfo_t *game_info, int y);
void delete_lines(GameInfo_t *game_info);
void set_lvl(GameInfo_t *game_info);
void set_speed(GameInfo_t *game_info);
void rotate(GameInfo_t *game_info);
void new_game(GameInfo_t *game_info);
void save_record(GameInfo_t *game_info);
void clear_all(GameInfo_t *game_info);
void move_right(GameInfo_t *game_info);
void move_left(GameInfo_t *game_info);
void fall(GameInfo_t *game_info);
void create_next_figure(GameInfo_t *game_info);
void create_first_figure(GameInfo_t *game_info);
void save_field(GameInfo_t *game_info);

#endif
