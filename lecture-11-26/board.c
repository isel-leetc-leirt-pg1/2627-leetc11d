
#include "board.h"
#include "utils.h"

void board_init_random(Board *board, int x, int y) {
    RGB pallete[] =  { c_orange, c_yellow, c_red, c_green };
    for (int r=0; r < BOARD_SIDE; ++r) {
        for (int c=0; c < BOARD_SIDE; ++c) {
             board->cells[r][c].clr = 
                pallete[random_range(0, 3)];
             board->cells[r][c].visible =
                random_range(0, 1) == 0 ? false : true;
        }
    }
    board->x = x;
    board->y = y;
}

void cell_draw(Board board, int r, int c) {
    int sx = board.x + c*CELL_SIZE;
    int sy = board.y + r*CELL_SIZE;
    RGB draw_clr;
    Cell cell = board.cells[r][c];
    if (cell.visible) draw_clr = cell.clr;
    else draw_clr = BACK_CLR;

    graph_rect(sx, sy, CELL_SIZE, CELL_SIZE, 
            draw_clr, true); 
}

void board_cell_change(Board *board, int r, int c) {
    board->cells[r][c].visible = !board->cells[r][c].visible;
}

void board_draw(Board board) {
    // desenhar as celulas do tabuleiro
    for (int r=0; r < BOARD_SIDE; ++r) {
        for (int c=0; c < BOARD_SIDE; ++c) {
            cell_draw(board, r, c);
        }
    }
    // desenhar as linhas horizontais
    int sy = board.y;
    for (int i=0; i <= BOARD_SIDE; ++i) {
        graph_line(board.x, sy, // ponto inicial
                   board.x + BOARD_SIZE-1, sy, //final
                    GRID_COLOR
                  );
        sy += CELL_SIZE;
    }

     // desenhar as linhas verticais
     int sx = board.x;
     for (int i=0; i <= BOARD_SIDE; ++i) {
        graph_line(
            sx, board.y, // ponto inicial
            sx, board.y + BOARD_SIZE-1, //final
                    GRID_COLOR
                  );
        sx += CELL_SIZE;
    }
}