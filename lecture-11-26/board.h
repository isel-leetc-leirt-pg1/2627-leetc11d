#include <pg/pglib.h>

#define BOARD_SIDE 4
#define CELL_SIZE 50
#define BOARD_SIZE (BOARD_SIDE*CELL_SIZE)
#define GRID_COLOR c_dgray
#define BACK_CLR c_white

typedef struct cell {
    // cor
    RGB clr;
    // visibilidade
    bool visible; // se false está escondida
} Cell;

typedef struct board {
    // localização do canto superior esquerdo
    int x, y;
    Cell cells[BOARD_SIDE][BOARD_SIDE];
} Board;

void board_init_random(Board *board, int x, int y);
void board_draw(Board b);
void board_cell_change(Board *board, int r, int c);