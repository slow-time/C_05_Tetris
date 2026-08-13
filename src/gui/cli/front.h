
#ifndef FRONT_H
#define FRONT_H

#include <ncurses.h>
#include <stddef.h>

#include "../../brick_game/tetris/figures.h"

typedef enum UserAction_t {
  Press_Start,
  Start,      // enter
  Pause,      // space
  Terminate,  // Esc
  Left,       // x++
  Right,      // x--
  Up,         // rotate
  Down,       // speed++
  Action      // down
} UserAction_t;

typedef struct GameInfo_t GameInfo_t;

void updateCurrentState(GameInfo_t *game_info);
void userInput(UserAction_t *action, bool hold, GameInfo_t *game_info);
void general(GameInfo_t *game_info);
void print_frame_field();
void print_display(GameInfo_t game_info);
void print_rectangle(int top_y, int bottom_y, int left_x, int right_x);
void print_data();
void print_field(GameInfo_t game_info);
void init_game();
void pressed_pause(GameInfo_t *game_info);
void press_enter_for_game(GameInfo_t game_info);
void game_over(GameInfo_t game_info);
void fast_down(GameInfo_t *game_info);
void move_dowm(GameInfo_t *game_info);

#endif