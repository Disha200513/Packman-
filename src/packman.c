/* Minimal colored Packman doodle.
   Build: gcc -std=c99 -O2 src/packman.c -o packman.exe
   Play:  W/A/S/D + Enter, Q + Enter to quit
*/
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define W 18
#define H 9
#define FRAME_SIZE 4096

#define WALL '#'
#define DOT '.'
#define EMPTY ' '

#define CLEAR "\x1b[2J\x1b[H"
#define RESET "\x1b[0m"
#define BLUE "\x1b[1;38;5;39m"
#define GOLD "\x1b[2;38;5;220m"
#define YELLOW "\x1b[1;38;5;226m"
#define PINK "\x1b[1;38;5;198m"
#define CYAN "\x1b[1;38;5;51m"

static char board[H][W + 1];
static int px, py, gx, gy;
static int score, dots;

static void enable_color(void) {
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (out != INVALID_HANDLE_VALUE && GetConsoleMode(out, &mode)) {
        SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

static void put_text(char **p, const char *s) {
    while (*s) *(*p)++ = *s++;
}

static void put_char(char **p, char c) {
    *(*p)++ = c;
}

static void init_game(void) {
    dots = 0;
    score = 0;

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            if (y == 0 || y == H - 1 || x == 0 || x == W - 1) {
                board[y][x] = WALL;
            } else {
                board[y][x] = DOT;
                dots++;
            }
        }
        board[y][W] = '\0';
    }

    /* A few small walls, keeping the map open and doodle-like. */
    int walls[][2] = {{4, 2}, {8, 2}, {13, 2}, {5, 6}, {10, 6}, {14, 6}};
    int wall_count = (int)(sizeof walls / sizeof walls[0]);
    for (int i = 0; i < wall_count; i++) {
        int x = walls[i][0], y = walls[i][1];
        board[y][x] = WALL;
        dots--;
    }

    px = W / 2;
    py = H / 2;
    gx = 2;
    gy = 2;

    if (board[py][px] == DOT) dots--;
    if (board[gy][gx] == DOT) dots--;
    board[py][px] = EMPTY;
    board[gy][gx] = EMPTY;
}

static int open_tile(int x, int y) {
    return x >= 0 && x < W && y >= 0 && y < H && board[y][x] != WALL;
}

static void draw(void) {
    char frame[FRAME_SIZE];
    char *p = frame;

    put_text(&p, CLEAR);
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            if (x == px && y == py) {
                put_text(&p, YELLOW);
                put_char(&p, '@');
            } else if (x == gx && y == gy) {
                put_text(&p, PINK);
                put_char(&p, 'G');
            } else if (board[y][x] == WALL) {
                put_text(&p, BLUE);
                put_char(&p, WALL);
            } else if (board[y][x] == DOT) {
                put_text(&p, GOLD);
                put_char(&p, DOT);
            } else {
                put_char(&p, EMPTY);
            }
        }
        put_char(&p, '\n');
    }
    put_text(&p, CYAN);
    p += sprintf(p, "Score: %d  Dots: %d\n", score, dots);
    put_text(&p, RESET);
    *p = '\0';

    fputs(frame, stdout);
}

static void move_player(char key) {
    int nx = px, ny = py;

    if (key == 'W') ny--;
    if (key == 'S') ny++;
    if (key == 'A') nx--;
    if (key == 'D') nx++;

    if (!open_tile(nx, ny)) return;

    if (board[ny][nx] == DOT) {
        board[ny][nx] = EMPTY;
        dots--;
        score += 10;
    }
    px = nx;
    py = ny;
}

static void move_ghost(void) {
    static const int dx[] = {0, 0, -1, 1};
    static const int dy[] = {-1, 1, 0, 0};
    int first = rand() % 4;

    for (int i = 0; i < 4; i++) {
        int d = (first + i) & 3;
        int nx = gx + dx[d], ny = gy + dy[d];
        if (open_tile(nx, ny)) {
            gx = nx;
            gy = ny;
            return;
        }
    }
}

int main(void) {
    char input[16];

    enable_color();
    srand((unsigned)time(NULL));
    init_game();

    while (1) {
        draw();
        if (px == gx && py == gy) {
            puts("Caught! Game over.");
            break;
        }
        if (dots == 0) {
            printf("You win! Final score: %d\n", score);
            break;
        }

        printf("Move W/A/S/D, Q quit: ");
        if (!fgets(input, sizeof input, stdin)) break;

        char key = (char)toupper((unsigned char)input[0]);
        if (key == 'Q') break;
        if (key == 'W' || key == 'A' || key == 'S' || key == 'D') {
            move_player(key);
            move_ghost();
        }
    }

    puts(RESET);
    return 0;
}
