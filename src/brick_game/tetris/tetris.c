#include "tetris.h"

#include "../../gui/cli/front.h"
#include "figures.h"

bool check_hold(int ch) {
  bool hold = false;
  if (ch == KEY_DOWN) {
    hold = true;
  }
  return hold;
}

void delete_line(GameInfo_t *game_info, int y) {
  for (int i = y; i > 0; i--) {
    for (int j = 0; j < 10; j++) {
      game_info->field[i][j] = game_info->field[i - 1][j];
    }
  }
  for (int j = 0; j < 10; j++) {
    game_info->field[0][j] = 0;
  }
}

void delete_lines(GameInfo_t *game_info) {
  int counter_y = 0;
  for (int i = 0; i < 20; i++) {
    int counter_x = 0;
    for (int j = 0; j < 10; j++) {
      if (game_info->field[i][j] == 1) {
        counter_x++;
      }
    }
    if (counter_x == 10) {
      counter_y++;
      delete_line(game_info, i);
      i--;
    }
  }
  if (counter_y == 1) {
    game_info->score += 100;
  } else if (counter_y == 2) {
    game_info->score += 300;
  } else if (counter_y == 3) {
    game_info->score += 700;
  } else if (counter_y >= 4) {
    game_info->score += 1500;
  }
  save_record(game_info);
}

void set_lvl(GameInfo_t *game_info) {
  int lvl = game_info->score / 600;
  if (lvl <= 9 && lvl != 0) {
    game_info->level = lvl + 1;
  }
}

void set_speed(GameInfo_t *game_info) {
  if (game_info->level <= 10) {
    game_info->speed = 100000 * (game_info->level - 1);
  }
}

void rotate(GameInfo_t *game_info) {
  bool can_rotate = false;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (game_info->current[i][j] != figures.form[1][i][j]) {
        can_rotate = true;
      }
    }
  }
  int result[5][5] = {0};
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      result[i][j] = game_info->current[j][i];
    }
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5 / 2; j++) {
      int temp = result[i][j];
      result[i][j] = result[i][4 - j];
      result[i][4 - j] = temp;
    }
  }

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (result[i][j] == 1) {
        int new_x = game_info->x_figure + j;
        if (new_x < 6 || new_x > 15) {
          can_rotate = false;
        }
      }
    }
  }
  if (can_rotate) {
    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        game_info->current[i][j] = result[i][j];
      }
    }
  }
}

void new_game(GameInfo_t *game_info) {
  game_info->score = 0;
  game_info->high_score = 0;
  FILE *file = fopen("record.txt", "r");
  if (file != NULL) {
    if (fscanf(file, "%d", &game_info->high_score) != 1) {
      game_info->high_score = 0;
    }
    fclose(file);
  }
  game_info->level = 1;
  game_info->speed = 0;
  game_info->game_over = false;
}

void save_record(GameInfo_t *game_info) {
  if (game_info->score > game_info->high_score) {
    game_info->high_score = game_info->score;
    FILE *file = fopen("record.txt", "w");
    if (file != NULL) {
      fprintf(file, "%d", game_info->high_score);
      fclose(file);
    }
  }
}

void clear_all(GameInfo_t *game_info) {
  game_info->score = 0;
  game_info->level = 1;
  game_info->x_figure = 0;
  game_info->y_figure = 0;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      game_info->current[i][j] = 0;
      game_info->next[i][j] = 0;
    }
  }
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      game_info->field[i][j] = 0;
    }
  }
  game_info->speed = 0;
  create_first_figure(game_info);
}

void move_right(GameInfo_t *game_info) {
  bool can_move = true;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (game_info->current[i][j] == 1 &&
          (game_info->x_figure + j >= 15 ||
           game_info->field[i + game_info->y_figure - 1]
                           [j + game_info->x_figure - 6] == 1)) {
        can_move = false;
      }
    }
  }
  if (can_move) {
    game_info->x_figure++;
  }
}

void move_left(GameInfo_t *game_info) {
  bool can_move = true;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (game_info->current[i][j] == 1 &&
          (game_info->x_figure + j <= 6 ||
           game_info->field[i + game_info->y_figure - 1]
                           [j + game_info->x_figure - 7] == 1)) {
        can_move = false;
      }
    }
  }
  if (can_move) {
    game_info->x_figure--;
  }
}

void fall(GameInfo_t *game_info) {
  bool falled = false;
  while (!falled) {
    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        if (game_info->current[i][j] == 1 &&
            (game_info->y_figure + i >= 20 ||
             game_info->field[game_info->y_figure + i]
                             [game_info->x_figure + j - 6] == 1)) {
          falled = true;
        }
      }
    }
    if (!falled) {
      game_info->y_figure++;
    }
  }
}

void create_next_figure(GameInfo_t *game_info) {
  srand(time(NULL));
  int obj = rand() % 7;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      game_info->current[i][j] = game_info->next[i][j];
    }
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      game_info->next[i][j] = figures.form[obj][i][j];
    }
  }
  game_info->x_figure = 9;
  game_info->y_figure = -3;
  game_info->color = game_info->color_next;
  game_info->color_next = rand() % 6 + 1;
}

void create_first_figure(GameInfo_t *game_info) {
  srand(time(NULL));
  int obj = rand() % 7;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      game_info->current[i][j] = figures.form[obj][i][j];
    }
  }
  srand(time(NULL) + 1);
  int obj_next = rand() % 7;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      game_info->next[i][j] = figures.form[obj_next][i][j];
    }
  }
  game_info->x_figure = 9;
  game_info->y_figure = -3;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      game_info->field[i][j] = 0;
    }
  }
  game_info->color = rand() % 6 + 1;
  game_info->color_next = rand() % 5 + 1;
}

void save_field(GameInfo_t *game_info) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (i + game_info->y_figure - 1 <= 0 && game_info->current[i][j] == 1) {
        game_info->game_over = true;
      }
      if (game_info->current[i][j] == 1 && !game_info->game_over) {
        game_info
            ->field[i + game_info->y_figure - 1][j + game_info->x_figure - 6] =
            1;
      }
    }
  }
}
