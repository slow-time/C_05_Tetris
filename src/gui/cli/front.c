#include "front.h"

#include "../../brick_game/tetris/figures.h"
#include "../../brick_game/tetris/tetris.h"

int main() {
  init_game();
  GameInfo_t game_info;
  create_first_figure(&game_info);
  new_game(&game_info);
  general(&game_info);
  endwin();
  return 0;
}

void general(GameInfo_t *game_info) {
  UserAction_t game_state = Press_Start;
  int ch;
  bool hold = false;
  bool game = true;
  while (game) {
    ch = getch();
    switch (ch) {
      case '\n':
      case '\r':
      case KEY_ENTER:
        if (game_state == Start) {
          game_state = Action;
        } else {
          game_state = Start;
        }
        break;
      case ' ':
        if (game_state == Pause) {
          game_state = Start;
        } else {
          game_state = Pause;
        }
        break;
      case 27:  // ESC
        if (game_state == Press_Start) {
          game = false;
        } else {
          game_state = Terminate;
        }
        break;
      case KEY_LEFT:
        game_state = Left;
        break;
      case KEY_RIGHT:
        game_state = Right;
        break;
      case KEY_UP:
        game_state = Up;
        break;
      case KEY_DOWN:
        game_state = Down;
        break;
    }
    hold = check_hold(ch);
    if (game) {
      userInput(&game_state, hold, game_info);
    }
  }
}

void userInput(UserAction_t *action, bool hold, GameInfo_t *game_info) {
  switch (*action) {
    case Press_Start:
      press_enter_for_game(*game_info);
      break;
    case Start:
      updateCurrentState(game_info);
      if (game_info->game_over) {
        *action = Terminate;
        game_info->game_over = false;
      }
      break;
    case Pause:
      pressed_pause(game_info);
      break;
    case Terminate:
      clear_all(game_info);
      *action = Press_Start;
      break;
    case Left:
      move_left(game_info);
      *action = Start;
      break;
    case Right:
      move_right(game_info);
      *action = Start;
      break;
    case Up:
      rotate(game_info);
      *action = Start;
      break;
    case Down:
      if (hold) {
        fast_down(game_info);
      } else {
        *action = Start;
      }
      break;
    case Action:
      fall(game_info);
      save_field(game_info);
      create_next_figure(game_info);
      *action = Start;
      break;
  }
}

void press_enter_for_game(GameInfo_t game_info) {
  print_display(game_info);
  attron(COLOR_PAIR(9));
  mvprintw(8, 5, "PRESS ENTER");
  mvprintw(10, 7, "TO START");
  mvprintw(12, 8, "TETRIS ");
  attron(COLOR_PAIR(9));
}

void pressed_pause(GameInfo_t *game_info) {
  print_display(*game_info);
  print_field(*game_info);
  attron(COLOR_PAIR(9));
  mvprintw(8, 8, "PAUSE");
  attron(COLOR_PAIR(9));
}

void updateCurrentState(GameInfo_t *game_info) {
  move_dowm(game_info);
  if (game_info->game_over) {
    game_over(*game_info);
  } else {
    print_display(*game_info);
    print_field(*game_info);
    delete_lines(game_info);
    set_lvl(game_info);
    set_speed(game_info);
  }
  refresh();
  if (game_info->game_over) {
    usleep(2000000);
  } else {
    usleep(1000000 - game_info->speed);
  }
  clear();
}

void init_game() {
  initscr();
  curs_set(0);
  noecho();
  cbreak();
  keypad(stdscr, TRUE);
  timeout(1);
  start_color();
  init_pair(1, COLOR_BLACK, COLOR_RED);
  init_pair(2, COLOR_BLACK, COLOR_BLUE);
  init_pair(3, COLOR_BLACK, COLOR_GREEN);
  init_pair(4, COLOR_BLACK, COLOR_YELLOW);
  init_pair(5, COLOR_BLACK, COLOR_MAGENTA);
  init_pair(6, COLOR_BLACK, COLOR_CYAN);
  init_pair(7, COLOR_BLACK, COLOR_WHITE);

  init_pair(8, COLOR_GREEN, COLOR_BLACK);
  init_pair(9, COLOR_RED, COLOR_BLACK);
  init_pair(10, COLOR_WHITE, COLOR_BLACK);
  init_pair(11, COLOR_BLACK, COLOR_BLACK);
  clear();
}

void print_display(GameInfo_t game_info) {
  print_rectangle(0, 21, 5, 16);
  attron(COLOR_PAIR(8));
  mvprintw(2, 20, "Record: ");
  mvprintw(6, 20, "Points: ");
  mvprintw(10, 20, "Level: ");
  mvprintw(14, 20, "Next figure: ");
  attroff(COLOR_PAIR(8));
  attron(COLOR_PAIR(10));
  mvprintw(4, 20, "%d", game_info.high_score);
  mvprintw(8, 20, "%d", game_info.score);
  mvprintw(12, 20, "%d", game_info.level);
  attroff(COLOR_PAIR(10));
}

void print_rectangle(int top_y, int bottom_y, int left_x, int right_x) {
  attron(COLOR_PAIR(8));
  mvaddch(top_y, left_x, ACS_ULCORNER);
  int i = left_x + 1;
  for (; i < right_x; i++) {
    mvaddch(top_y, i, ACS_HLINE);
  }
  mvaddch(top_y, i, ACS_URCORNER);
  for (int i = top_y + 1; i < bottom_y; i++) {
    mvaddch(i, left_x, ACS_VLINE);
    mvaddch(i, right_x, ACS_VLINE);
  }
  mvaddch(bottom_y, left_x, ACS_LLCORNER);
  i = left_x + 1;
  for (; i < right_x; i++) mvaddch(bottom_y, i, ACS_HLINE);
  mvaddch(bottom_y, i, ACS_LRCORNER);
  attroff(COLOR_PAIR(8));
}

void move_dowm(GameInfo_t *game_info) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (game_info->next[i][j] == 1) {
        attron(COLOR_PAIR(game_info->color_next));
        mvaddch(i + 15, j + 22, '#');
        attroff(COLOR_PAIR(game_info->color_next));
      }
      if (game_info->current[i][j] == 1 &&
          (i + game_info->y_figure == 20 ||
           game_info->field[i + game_info->y_figure]
                           [j + game_info->x_figure - 6] == 1)) {
        save_field(game_info);
        create_next_figure(game_info);
      } else if (game_info->current[i][j] == 1) {
        attron(COLOR_PAIR(game_info->color));
        mvaddch(i + game_info->y_figure, j + game_info->x_figure, '#');
        attroff(COLOR_PAIR(game_info->color));
      }
    }
  }
  game_info->y_figure++;
}

void print_field(GameInfo_t game_info) {
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      if (game_info.field[i][j] == 1) {
        attron(COLOR_PAIR(7));
        mvaddch(i + 1, j + 6, '#');
        attroff(COLOR_PAIR(7));
      }
    }
  }
}

void game_over(GameInfo_t game_info) {
  print_display(game_info);
  attron(COLOR_PAIR(9));
  mvprintw(10, 6, "GAME OVER");
  attron(COLOR_PAIR(9));
}

void fast_down(GameInfo_t *game_info) {
  game_info->speed = 1000;
  move_dowm(game_info);
  print_display(*game_info);
  print_field(*game_info);
  refresh();
  clear();
}