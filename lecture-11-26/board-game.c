#include "board.h"
#include "utils.h"

#define WINDOW_W 800
#define WINDOW_H 600

Board board1;

typedef struct place {
    int r, c;
} Place;

Place screen_to_board(Board board, int x, int y) {
    Place p;

    p.r = (y - board.y)/CELL_SIZE;
    p.c = (x - board.x)/CELL_SIZE;
    return p;
}

bool board_inside(Board board, int x, int y) {
    return x >= board.x && x <= board.x + BOARD_SIZE &&
           y >= board.y && y <= board.y + BOARD_SIZE;
}

void mouse_handler(MouseEvent me) {

        if (me.type == MOUSE_BUTTON_EVENT && 
            me.state == BUTTON_PRESSED &&
            me.button == BUTTON_LEFT) {

                printf("me!\n");

            if (board_inside(board1, me.x, me.y) ) {
                printf("inside!\n");
                Place p = screen_to_board(board1, me.x, me.y);
                printf("cell (%d,%d)!\n", p.r, p.c);
                board_cell_change(&board1, p.r, p.c);
                board_draw(board1);
            }
        }
}
int main() {
    random_init();

  
    board_init_random(&board1, 100, 200);
    //board_init_random(&board2, 400, 200);
  


    graph_init2("colors board", WINDOW_W, WINDOW_H);
    board_draw(board1);
    //board_draw(board2);

    graph_regist_mouse_handler(mouse_handler);
    graph_start();
}