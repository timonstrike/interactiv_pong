#include <stdio.h>
#include <ncurses.h>
/*#include "include/curses.h"*/

void play_field(int field_width, int field_height, int left_racket_x, int left_racket_y, int right_racket_x,
                int right_racket_y, int ball_x, int ball_y);
void print_score(int left_score, int right_score);
void print_win(int field_width, int field_height, int winner);
void print_start(int field_width, int field_height);

int main(void) {
    int field_width = 80, field_height = 25;
    int win_score = 21, left_score = 0, right_score = 0;

    int left_racket_x = 4, left_racket_y = field_height / 2 - 1;
    int right_racket_x = field_width - 5, right_racket_y = field_height / 2 - 1;

    int ball_x = field_width / 2 - 1, ball_y = field_height / 2;
    int ball_dx = -1, ball_dy = 1;

    int command;

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    timeout(75);
    keypad(stdscr, TRUE);

    print_start(field_width, field_height);

    timeout(-1);

    do {
        command = getch();
    } while (command == ERR || command == KEY_MOUSE || command == KEY_UP || command == KEY_DOWN);

    timeout(75);

    while (left_score != win_score && right_score != win_score) {
        clear();

        print_score(left_score, right_score);
        play_field(field_width, field_height, left_racket_x, left_racket_y, right_racket_x, right_racket_y,
                   ball_x, ball_y);

        refresh();

        command = getch();

        if ((command == 'A' || command == 'a') && left_racket_y > 1)
            left_racket_y--;
        else if ((command == 'Z' || command == 'z') && left_racket_y + 3 < field_height - 1)
            left_racket_y++;
        else if ((command == 'K' || command == 'k') && right_racket_y > 1)
            right_racket_y--;
        else if ((command == 'M' || command == 'm') && right_racket_y + 3 < field_height - 1)
            right_racket_y++;

        int is_left = (ball_x + ball_dx <= left_racket_x + 1 &&
                       (ball_y >= left_racket_y && ball_y <= left_racket_y + 2));
        int is_right = (ball_x + ball_dx >= right_racket_x - 1 &&
                        (ball_y >= right_racket_y && ball_y <= right_racket_y + 2));

        if (is_left || is_right) {
            ball_dx *= -1;
        }

        if (ball_y <= 1 || ball_y >= field_height - 2) {
            ball_dy *= -1;
        }

        ball_x += ball_dx;
        ball_y += ball_dy;

        if (ball_x <= 0) {
            right_score++;
            ball_x = field_width / 2 - 1;
            ball_y = field_height / 2;
            ball_dx = 1;
        } else if (ball_x >= field_width - 1) {
            left_score++;
            ball_x = field_width / 2 - 1;
            ball_y = field_height / 2;
            ball_dx = -1;
        }
    }

    clear();
    if (left_score > right_score) {
        print_win(field_width, field_height, 1);
    } else {
        print_win(field_width, field_height, 2);
    }
    refresh();
    timeout(-1);
    getch();

    def_prog_mode();
    endwin();
    printf("\n");

    return 0;
}

void play_field(int field_width, int field_height, int left_racket_x, int left_racket_y, int right_racket_x,
                int right_racket_y, int ball_x, int ball_y) {
    for (int h = 0; h < field_height; h++) {
        for (int w = 0; w < field_width; w++) {
            if (h == 0 || h == field_height - 1) {
                printw("-");
            } else if (w == 0 || w == field_width - 1) {
                printw("|");
            } else if (w == left_racket_x &&
                       (h == left_racket_y || h == left_racket_y + 1 || h == left_racket_y + 2)) {
                printw("|");
            } else if (w == right_racket_x &&
                       (h == right_racket_y || h == right_racket_y + 1 || h == right_racket_y + 2)) {
                printw("|");
            } else if (w == ball_x && h == ball_y) {
                printw("o");
            } else {
                printw(" ");
            }
        }
        printw("\n");
    }
}

void print_score(int left_score, int right_score) { printw("%39d  %-2d\n", left_score, right_score); }

void print_win(int field_width, int field_height, int winner) {
    for (int h = 0; h < field_height; h++) {
        for (int w = 0; w < field_width; w++) {
            if (h == 0 || h == field_height - 1) {
                printw("-");
            } else if (w == 0 || w == field_width - 1) {
                printw("|");
            } else {
                printw(" ");
            }
        }
        printw("\n");
    }

    int text_x = (field_width - 12) / 2;
    int text_y = field_height / 2;

    mvprintw(text_y, text_x, "PLAYER %d WIN", winner);
}

void print_start(int field_width, int field_height) {
    for (int h = 0; h < field_height; h++) {
        for (int w = 0; w < field_width; w++) {
            if (h == 0 || h == field_height - 1) {
                printw("-");
            } else if (w == 0 || w == field_width - 1) {
                printw("|");
            } else {
                printw(" ");
            }
        }
        printw("\n");
    }

    int text_x = (field_width - 22) / 2;
    int text_y = field_height / 2;

    mvprintw(text_y, text_x, "PRESS ANY KEY TO START");
}