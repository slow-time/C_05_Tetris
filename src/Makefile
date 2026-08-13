CC = gcc
FLAGS = -Wall -Werror -Wextra --std=gnu11 -lncurses
INSTALL_DIR = /usr/local/games

all: install

s21_tetris.a:
	@mkdir -p tetris/library
	$(CC) $(FLAGS) -c brick_game/tetris/tetris.c brick_game/tetris/figures.c  -lncurses
	ar rcs s21_tetris.a *.o  
	ranlib s21_tetris.a
	rm *.o
	mv s21_tetris.a tetris/library/

install: s21_tetris.a
	@mkdir -p tetris/game
	$(CC) $(FLAGS) gui/cli/front.c -lncurses tetris/library/s21_tetris.a -o tetris/game/s21_tetris
	./tetris/game/s21_tetris

test: 
	$(CC) $(FLAGS) test.c -L. tetris/library/s21_tetris.a -lcheck -lm -lpthread -lsubunit -o s21_test
	./s21_test

gcov_report:
	mkdir logs 
	$(CC) $(FLAGS) -fprofile-arcs -ftest-coverage brick_game/tetris/tetris.c brick_game/tetris/figures.c  test.c -o logs/gcov -lcheck -lm -lsubunit
	./logs/gcov
	gcovr --html-details -o logs/index.html --exclude test.c
	rm logs/*.gcda logs/*.gcno logs/gcov


dvi:
	@mkdir -p docs/
	@echo "# Project C7_BrickGame_v1.0 Documentation" > docs/manual.tex
	@echo "## Controls" >> docs/manual.tex
	@echo "- Start: Enter" >> docs/manual.tex
	@echo "- Pause: Space" >> docs/manual.tex
	@echo "- Move Left: Left Arrow" >> docs/manual.tex
	@echo "- Move Right: Right Arrow" >> docs/manual.tex
	@echo "- Drop: Enter" >> docs/manual.tex
	@echo "- Rotate: Up Arrow" >> docs/manual.tex
	@echo "- Accleration: Down Arrow" >> docs/manual.tex
	@echo "- Terminate: Esc" >> docs/manual.tex
	@echo "- Exit: Esc" >> docs/manual.tex
	@echo "## Scoring System" >> docs/manual.tex
	@echo "- 1 line: 100 points" >> docs/manual.tex
	@echo "- 2 lines: 300 points" >> docs/manual.tex
	@echo "- 3 lines: 700 points" >> docs/manual.tex
	@echo "- 4 lines: 1500 points" >> docs/manual.tex
	@echo "## Levels" >> docs/manual.tex
	@echo "Every 600 points increases level (max 10 levels)." >> docs/manual.tex
	@echo "Higher levels increase falling speed." >> docs/manual.tex
	@echo "Documentation generated: docs/manual.tex"

dist: 
	@mkdir -p s21_tetris_dist/src
	@cp -r gui brick_game test.c Makefile s21_tetris_dist/src
	@tar -czf s21_tetris_dist.tar.gz s21_tetris_dist
	@rm -rf s21_tetris_dist

start:
	./tetris/game/s21_tetris

uninstall:
	rm -rf tetris


check_style:
	cp ../materials/linters/.clang-format .
	clang-format -n brick_game/tetris/*.c brick_game/tetris/*.h gui/cli/*.c gui/cli/*.h *.c

set_slyle:
	cp ../materials/linters/.clang-format .
	clang-format -i brick_game/tetris/*.c brick_game/tetris/*.h gui/cli/*.c gui/cli/*.h *.c

valgr:
	valgrind --tool=memcheck --leak-check=yes ./s21_test

rebuild: clean all

clean: uninstall
	rm -f tetris/game/s21_tetris s21_test tetris/library/s21_tetris.a record.txt tetris/game/record.txt s21_tetris_dist.tar.gz
	rm -rf logs
	rm -rf docs



