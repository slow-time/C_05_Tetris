#include <check.h>

#include "brick_game/tetris/tetris.h"

START_TEST(check_hold_true) { ck_assert_int_eq(true, check_hold(KEY_DOWN)); }
END_TEST

START_TEST(check_hold_false) { ck_assert_int_eq(false, check_hold(KEY_UP)); }
END_TEST

START_TEST(delete_lines_1) {
  GameInfo_t test_info;
  test_info.score = 0;
  test_info.high_score = 200;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      if (i == 2) {
        test_info.field[i][j] = 1;
      } else {
        test_info.field[i][j] = 0;
      }
    }
  }
  delete_lines(&test_info);
  ck_assert_int_eq(test_info.score, 100);
  ck_assert_int_eq(test_info.high_score, 200);
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      ck_assert_int_eq(test_info.field[i][j], 0);
    }
  }
}
END_TEST

START_TEST(delete_lines_2) {
  GameInfo_t test_info;
  test_info.score = 0;
  test_info.high_score = 100;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      if (i == 1 || i == 2) {
        test_info.field[i][j] = 1;
      } else {
        test_info.field[i][j] = 0;
      }
    }
  }
  delete_lines(&test_info);
  ck_assert_int_eq(test_info.score, 300);
  ck_assert_int_eq(test_info.high_score, 300);
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      ck_assert_int_eq(test_info.field[i][j], 0);
    }
  }
}
END_TEST

START_TEST(delete_lines_3) {
  GameInfo_t test_info;
  test_info.score = 0;
  test_info.high_score = 100;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      if (i == 1 || i == 2 || i == 3) {
        test_info.field[i][j] = 1;
      } else {
        test_info.field[i][j] = 0;
      }
    }
  }
  delete_lines(&test_info);
  ck_assert_int_eq(test_info.score, 700);
  ck_assert_int_eq(test_info.high_score, 700);
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      ck_assert_int_eq(test_info.field[i][j], 0);
    }
  }
}
END_TEST

START_TEST(delete_lines_4) {
  GameInfo_t test_info;
  test_info.score = 0;
  test_info.high_score = 100;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      if (i == 1 || i == 2 || i == 3 || i == 4) {
        test_info.field[i][j] = 1;
      } else {
        test_info.field[i][j] = 0;
      }
    }
  }
  delete_lines(&test_info);
  ck_assert_int_eq(test_info.score, 1500);
  ck_assert_int_eq(test_info.high_score, 1500);
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      ck_assert_int_eq(test_info.field[i][j], 0);
    }
  }
}
END_TEST

START_TEST(level_1) {
  GameInfo_t test_info;
  test_info.score = 600;
  set_lvl(&test_info);
  ck_assert_int_eq(test_info.level, 2);
}
END_TEST

START_TEST(level_2) {
  GameInfo_t test_info;
  test_info.score = 1400;
  set_lvl(&test_info);
  ck_assert_int_eq(test_info.level, 3);
}
END_TEST

START_TEST(level_3) {
  GameInfo_t test_info;
  test_info.score = 2400;
  set_lvl(&test_info);
  ck_assert_int_eq(test_info.level, 5);
}
END_TEST

START_TEST(speed_1) {
  GameInfo_t test_info;
  test_info.level = 2;
  set_speed(&test_info);
  ck_assert_int_eq(test_info.speed, 100000);
}
END_TEST

START_TEST(speed_2) {
  GameInfo_t test_info;
  test_info.level = 5;
  set_speed(&test_info);
  ck_assert_int_eq(test_info.speed, 400000);
}
END_TEST

START_TEST(speed_3) {
  GameInfo_t test_info;
  test_info.level = 8;
  set_speed(&test_info);
  ck_assert_int_eq(test_info.speed, 700000);
}
END_TEST

START_TEST(speed_4) {
  GameInfo_t test_info;
  test_info.level = 10;
  set_speed(&test_info);
  ck_assert_int_eq(test_info.speed, 900000);
}
END_TEST

START_TEST(speed_5) {
  GameInfo_t test_info;
  test_info.level = 10;
  set_speed(&test_info);
  test_info.level = 11;
  set_speed(&test_info);
  ck_assert_int_eq(test_info.speed, 900000);
}
END_TEST

START_TEST(rotate_1) {
  GameInfo_t test_info;
  test_info.x_figure = 8;
  test_info.y_figure = 3;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (figures.form[0][i][j] == 1) {
        test_info.current[i][j] = 1;
      } else {
        test_info.current[i][j] = 0;
      }
    }
  }
  rotate(&test_info);
  rotate(&test_info);
  rotate(&test_info);
  rotate(&test_info);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      ck_assert_int_eq(figures.form[0][i][j], test_info.current[i][j]);
    }
  }
}
END_TEST

START_TEST(rotate_2) {
  GameInfo_t test_info;
  test_info.x_figure = 8;
  test_info.y_figure = 3;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (figures.form[1][i][j] == 1) {
        test_info.current[i][j] = 1;
      } else {
        test_info.current[i][j] = 0;
      }
    }
  }
  rotate(&test_info);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      ck_assert_int_eq(figures.form[1][i][j], test_info.current[i][j]);
    }
  }
  rotate(&test_info);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      ck_assert_int_eq(figures.form[1][i][j], test_info.current[i][j]);
    }
  }
}
END_TEST

START_TEST(rotate_3) {
  GameInfo_t test_info;
  test_info.x_figure = 8;
  test_info.y_figure = 3;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (figures.form[2][i][j] == 1) {
        test_info.current[i][j] = 1;
      } else {
        test_info.current[i][j] = 0;
      }
    }
  }
  rotate(&test_info);
  rotate(&test_info);
  rotate(&test_info);
  rotate(&test_info);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      ck_assert_int_eq(figures.form[2][i][j], test_info.current[i][j]);
    }
  }
}
END_TEST

START_TEST(rotate_4) {
  GameInfo_t test_info;
  test_info.x_figure = 8;
  test_info.y_figure = 3;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (figures.form[3][i][j] == 1) {
        test_info.current[i][j] = 1;
      } else {
        test_info.current[i][j] = 0;
      }
    }
  }
  rotate(&test_info);
  int result[5][5] = {{0, 0, 0, 0, 0},
                      {0, 1, 1, 0, 0},
                      {0, 1, 0, 0, 0},
                      {0, 1, 0, 0, 0},
                      {0, 0, 0, 0, 0}};

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      ck_assert_int_eq(result[i][j], test_info.current[i][j]);
    }
  }
}
END_TEST

START_TEST(rotate_5) {
  GameInfo_t test_info;
  test_info.x_figure = 8;
  test_info.y_figure = 3;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (figures.form[4][i][j] == 1) {
        test_info.current[i][j] = 1;
      } else {
        test_info.current[i][j] = 0;
      }
    }
  }
  rotate(&test_info);
  rotate(&test_info);
  rotate(&test_info);
  rotate(&test_info);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      ck_assert_int_eq(figures.form[4][i][j], test_info.current[i][j]);
    }
  }
}
END_TEST

START_TEST(new_game_1) {
  GameInfo_t test_info;
  new_game(&test_info);
  ck_assert_int_eq(test_info.score, 0);
  ck_assert_int_eq(test_info.level, 1);
  ck_assert_int_eq(test_info.speed, 0);
  ck_assert_int_eq(test_info.game_over, false);
  int record;
  FILE *file = fopen("record.txt", "r");
  if (file != NULL) {
    if (fscanf(file, "%d", &record) != 1) {
      record = 0;
    }
    fclose(file);
  }
  ck_assert_int_eq(test_info.high_score, record);
}
END_TEST

START_TEST(save_record_1) {
  GameInfo_t test_info;
  test_info.score = 100;
  test_info.high_score = 6000;
  save_record(&test_info);
  ck_assert_int_eq(test_info.high_score, 6000);
}
END_TEST

START_TEST(save_record_2) {
  GameInfo_t test_info;
  test_info.score = 60000;
  test_info.high_score = 100;
  save_record(&test_info);

  int record;
  FILE *file = fopen("record.txt", "r");
  if (file != NULL) {
    if (fscanf(file, "%d", &record) != 1) {
      record = 0;
    }
    fclose(file);
  }
  ck_assert_int_eq(test_info.high_score, record);
}
END_TEST

START_TEST(clear_all_1) {
  GameInfo_t test_info;
  test_info.score = 700;
  test_info.level = 2;
  test_info.speed = 10000;
  test_info.x_figure = 7;
  test_info.y_figure = 10;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      if (i == 2) {
        test_info.field[i][j] = 1;
      } else {
        test_info.field[i][j] = 0;
      }
    }
  }
  clear_all(&test_info);
  ck_assert_int_eq(test_info.score, 0);
  ck_assert_int_eq(test_info.level, 1);
  ck_assert_int_eq(test_info.speed, 0);
  ck_assert_int_eq(test_info.x_figure, 9);
  ck_assert_int_eq(test_info.y_figure, -3);
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      ck_assert_int_eq(test_info.field[i][j], 0);
    }
  }
}
END_TEST

START_TEST(move_right_1) {
  GameInfo_t test_info;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      test_info.field[i][j] = 0;
    }
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (j == 4) {
        test_info.current[i][j] = 1;
      } else
        test_info.current[i][j] = 0;
    }
  }
  test_info.x_figure = 15;
  move_right(&test_info);
  ck_assert_int_eq(test_info.x_figure, 15);
}
END_TEST

START_TEST(move_right_2) {
  GameInfo_t test_info;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      if (i >= 10) {
        test_info.field[i][j] = 1;
      } else {
        test_info.field[i][j] = 0;
      }
    }
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (j == 4) {
        test_info.current[i][j] = 1;
      } else
        test_info.current[i][j] = 0;
    }
  }
  test_info.x_figure = 9;
  test_info.y_figure = 10;
  move_right(&test_info);
  ck_assert_int_eq(test_info.x_figure, 9);
}
END_TEST

START_TEST(move_right_3) {
  GameInfo_t test_info;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      test_info.field[i][j] = 0;
    }
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (j == 4) {
        test_info.current[i][j] = 1;
      } else
        test_info.current[i][j] = 0;
    }
  }
  test_info.x_figure = 10;
  test_info.y_figure = 10;
  move_right(&test_info);
  ck_assert_int_eq(test_info.x_figure, 11);
}
END_TEST

START_TEST(move_left_1) {
  GameInfo_t test_info;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      test_info.field[i][j] = 0;
    }
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (j == 0) {
        test_info.current[i][j] = 1;
      } else
        test_info.current[i][j] = 0;
    }
  }
  test_info.x_figure = 6;
  move_left(&test_info);
  ck_assert_int_eq(test_info.x_figure, 6);
}
END_TEST

START_TEST(move_left_2) {
  GameInfo_t test_info;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      if (i <= 10) {
        test_info.field[i][j] = 1;
      } else {
        test_info.field[i][j] = 0;
      }
    }
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (j == 0) {
        test_info.current[i][j] = 1;
      } else
        test_info.current[i][j] = 0;
    }
  }
  test_info.x_figure = 16;
  test_info.y_figure = 10;
  move_left(&test_info);
  ck_assert_int_eq(test_info.x_figure, 16);
}
END_TEST

START_TEST(move_left_3) {
  GameInfo_t test_info;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      test_info.field[i][j] = 0;
    }
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (j == 0) {
        test_info.current[i][j] = 1;
      } else
        test_info.current[i][j] = 0;
    }
  }
  test_info.x_figure = 10;
  test_info.y_figure = 10;
  move_left(&test_info);
  ck_assert_int_eq(test_info.x_figure, 9);
}
END_TEST

START_TEST(fall_enter) {
  GameInfo_t test_info;
  test_info.x_figure = 9;
  test_info.y_figure = -3;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      test_info.field[i][j] = 0;
    }
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (figures.form[3][i][j] == 1) {
        test_info.current[i][j] = 1;
      } else {
        test_info.current[i][j] = 0;
      }
    }
  }

  fall(&test_info);

  ck_assert_int_eq(test_info.y_figure, 17);
}
END_TEST

START_TEST(create_figure) {
  GameInfo_t test_info;
  create_first_figure(&test_info);
  ck_assert_int_eq(test_info.y_figure, -3);
  ck_assert_int_eq(test_info.x_figure, 9);
  ck_assert_int_eq(test_info.color <= 6 && test_info.color >= 1, true);
  ck_assert_int_eq(test_info.color_next <= 6 && test_info.color_next >= 1,
                   true);

  int result[5][5];
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      result[i][j] = test_info.next[i][j];
    }
  }

  create_next_figure(&test_info);

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      ck_assert_int_eq(result[i][j], test_info.current[i][j]);
    }
  }

  ck_assert_int_eq(test_info.y_figure, -3);
  ck_assert_int_eq(test_info.x_figure, 9);
  ck_assert_int_eq(test_info.color <= 6 && test_info.color >= 1, true);
  ck_assert_int_eq(test_info.color_next <= 6 && test_info.color_next >= 1,
                   true);
}
END_TEST

START_TEST(save_field_1) {
  GameInfo_t test_info;
  test_info.x_figure = 9;
  test_info.y_figure = -3;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (figures.form[3][i][j] == 1) {
        test_info.current[i][j] = 1;
      } else {
        test_info.current[i][j] = 0;
      }
    }
  }

  save_field(&test_info);

  ck_assert_int_eq(test_info.game_over, true);
}
END_TEST

START_TEST(save_field_2) {
  GameInfo_t test_info;
  test_info.game_over = false;
  test_info.x_figure = 9;
  test_info.y_figure = 17;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      test_info.field[i][j] = 0;
    }
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (figures.form[3][i][j] == 1) {
        test_info.current[i][j] = 1;
      } else {
        test_info.current[i][j] = 0;
      }
    }
  }

  save_field(&test_info);

  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      if ((i == 19 && (j >= 4 && j <= 6)) || (i == 18 && j == 4)) {
        ck_assert_int_eq(test_info.field[i][j], 1);
      } else {
        ck_assert_int_eq(test_info.field[i][j], 0);
      }
    }
  }

  ck_assert_int_eq(test_info.game_over, false);
}
END_TEST

int main(void) {
  Suite *s = suite_create("Core");
  TCase *tc = tcase_create("Core");
  SRunner *sr = srunner_create(s);
  int nf;
  suite_add_tcase(s, tc);

  tcase_add_test(tc, check_hold_true);
  tcase_add_test(tc, check_hold_false);
  tcase_add_test(tc, delete_lines_1);
  tcase_add_test(tc, delete_lines_2);
  tcase_add_test(tc, delete_lines_3);
  tcase_add_test(tc, delete_lines_4);
  tcase_add_test(tc, level_1);
  tcase_add_test(tc, level_2);
  tcase_add_test(tc, level_3);
  tcase_add_test(tc, speed_1);
  tcase_add_test(tc, speed_2);
  tcase_add_test(tc, speed_3);
  tcase_add_test(tc, speed_4);
  tcase_add_test(tc, speed_5);
  tcase_add_test(tc, rotate_1);
  tcase_add_test(tc, rotate_2);
  tcase_add_test(tc, rotate_3);
  tcase_add_test(tc, rotate_4);
  tcase_add_test(tc, rotate_5);
  tcase_add_test(tc, new_game_1);
  tcase_add_test(tc, save_record_1);
  tcase_add_test(tc, save_record_2);
  tcase_add_test(tc, clear_all_1);
  tcase_add_test(tc, move_right_1);
  tcase_add_test(tc, move_right_2);
  tcase_add_test(tc, move_right_3);
  tcase_add_test(tc, move_left_1);
  tcase_add_test(tc, move_left_2);
  tcase_add_test(tc, move_left_3);
  tcase_add_test(tc, fall_enter);
  tcase_add_test(tc, create_figure);
  tcase_add_test(tc, save_field_1);
  tcase_add_test(tc, save_field_2);

  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_ENV);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  return nf == 0 ? 0 : 1;
}
