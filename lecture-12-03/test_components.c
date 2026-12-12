/**
 * Este programa ilustra a utilização de componentes gráficos
 * para apresentar mensagens na consola gráfica com determinado 
 * formato e apresentação (MsgView), e de componentes adicionais que 
 * utilizam MsgView. Um relógio com minutos e segundos (Clock) e 
 * Contador númerico (Counter)
 * 
 * Compilação:
 * 		gcc -o test_components -Wall  test_components.c components.c -lpg
 *
 */
 

#include <pg/graphics.h>
#include <pg/components.h>
#include <stdbool.h>

// dimensões da janela gráfica
#define WINDOW_W 1024
#define WINDOW_H 768

// período dos eventos de timer
#define TIMER_BASE 1000
  
// CORES 
#define BACK_COLOR graph_rgb(36,128,75)
#define C_YELLOW graph_rgb(255, 255, 0)

// teclas 
#define PAUSE 		'p'
#define CONTINUE 	'c'

// teclas de direção

#define UP 	  SDLK_UP
#define LEFT  SDLK_LEFT
#define DOWN  SDLK_DOWN
#define RIGHT SDLK_RIGHT

// posições e dimensões dos componentes

#define E_VIEWER_X 50
#define KE_VIEWER_Y 200
#define ME_VIEWER_Y 350
#define E_VIEWER_MAX_CHARS 100
#define E_VIEWER_MARGIN	20

#define CLOCK_X (WINDOW_W-150)
#define CLOCK_Y  20

#define RESTART_BT_X  E_VIEWER_X
#define RESTART_BT_Y  CLOCK_Y

#define TIMER_X (RESTART_BT_X + 100)
#define TIMER_Y (CLOCK_Y+10)
#define TIMER_MINUTS 2
#define TIMER_SECS 30

#define UP_X	50
#define DOWN_X	200
#define LEFT_X	350
#define RIGHT_X	500

#define COUNTER_Y 500

#define COUNTER_DIGITS 4

#define CMARGIN_X 10
#define CMARGIN_Y 10
 

/* Variáveis globais */

Clock timer;			// temporizador
Clock theClock;			// componente relógio
MsgView kEventView;		// para visualização do evento de teclado
MsgView mEventView;     // para visualização dos eventos de rato
Button restartBut;		// para restart do temporizador

// contadores de teclas de direção
Counter countUp, countLeft, countRight, countDown; 

bool paused = false;	// indica se o relógio está pausado
 

/**
 * Handler de passagem de tempo
 */
void timer_handler() {
	if (!paused) {
		// atualização do relógio
		clk_tick(&theClock);
		clk_show(&theClock);

		// atualização do temprizador
		if (clk_down_tick(&timer) == CHRON_TIMEOUT) {
			chrono_restart(&timer, TIMER_MINUTS, TIMER_SECS);
		}
		clk_show(&timer);
	}
}


/**
 * Apresentação do evento de teclado
 */
void showKeyEvent(KeyEvent ke) {
	char msg[128];
	sprintf(msg, "state=%s, kscan=%d, ksym=%d, keyName=%s",  
		ke.state == KEY_PRESSED ? "Key Pressed" : "Key Released", ke.keyscan, ke.keysym, ke.keyName);
	mv_show_text(&kEventView, msg, ALIGN_LEFT);
}

int old_x, old_y; // para não mostrar todos os eventos de movimento

/**
 * Apresentação do evento de rato
 */
void showMouseEvent(MouseEvent me) {
	char msg[128];
    
    char *state;
    if (me.state == BUTTON_PRESSED) state = "BUTTON_PRESSED";
    else if (me.state == BUTTON_RELEASED) state = "BUTTON_RELEASED";
    else if (me.state == BUTTON_CLICK) state = "BUTTON_CLICK";
    else state = "BUTTON_NOT_PRESSED";
    
    
    char *button;
    if (me.button == BUTTON_LEFT) button = "BUTTON_LEFT";
    else if (me.button == BUTTON_RIGHT) button = "BUTTON_RIGHT";
    else button = "BUTTON_NONE";
 
    switch(me.type) {
        case MOUSE_MOTION_EVENT:
            if (abs(me.x - old_x) > 30 || abs(me.y - old_y) > 30) {
				sprintf(msg, "type=MOUSE_MOTION_EVENT, button=%s, state=%s, x=%d, y=%d, dx=%d, dy=%d", 
							  button, state, me.x, me.y, me.dx, me.dy);
				mv_show_text(&mEventView, msg, ALIGN_LEFT);	 
				old_x = me.x; old_y = me.y;
			}
			break;
        case MOUSE_BUTTON_EVENT:
            sprintf(msg, "type=MOUSE_BUTTON_EVENT, button=%s, state=%s, x=%d, y=%d", 
                          button, state, me.x, me.y);
            mv_show_text(&mEventView, msg, ALIGN_LEFT);
            break;
    }              
	 
}

void press_button(int x, int y) {
	if (bt_selected(&restartBut, x, y)) {
		bt_draw(&restartBut, BUTTON_PRESSED);
	} 
}

void release_button(int x, int y) {
	if (bt_selected(&restartBut, x, y)) {
		bt_draw(&restartBut, BUTTON_RELEASED);
		chrono_restart(&timer, TIMER_MINUTS, TIMER_SECS);
		clk_show(&timer);
	} 
}


/**
 *  Handler de eventos de teclado
 */
void mouse_handler(MouseEvent me) {
    showMouseEvent(me);
	// select buttons
	if (me.type == MOUSE_BUTTON_EVENT && me.state == BUTTON_PRESSED &&
			me.button == BUTTON_LEFT) {
		press_button(me.x, me.y);
	}
	// release buttons
	if (me.type == MOUSE_BUTTON_EVENT && me.state == BUTTON_RELEASED &&
			me.button == BUTTON_LEFT) {
		release_button(me.x, me.y);
	}
}


void process_keys(KeyEvent ke) {
	
	// ajustar os contadores de teclas de direção
	// e definir ou retirar o estado de pausa
	switch(ke.keysym) {
		case UP:
			ct_inc(&countUp);
			break;
		case LEFT:
			ct_inc(&countLeft);
			break;
		case DOWN:
			ct_inc(&countDown);
			break;
		case RIGHT:
			ct_inc(&countRight);
			break;
		case PAUSE:
			paused = true;
			break;
		case CONTINUE:
			paused = false;
			break;
			
		default:
			break;
	}	
} 


/**
 *  Handler de eventos de teclado
 */
void key_handler(KeyEvent ke) {
	
	// mostrar o evento na caixa de texto correspondente
	showKeyEvent(ke);
	
	// só produz efeito se for evento de tecla premida
	if (ke.state != KEY_PRESSED) return;
	
	process_keys(ke);
}

/**
 * preenchimento do background com a respetiva côr
 */
void fill_background() {
	graph_rect(0,0, WINDOW_W, WINDOW_H, BACK_COLOR, true);
}

/**
 * função de criação e apresentação inicial dos componentes gráficos
 */
void create_components() {
	// criação do restart do temporizador
	bt_create(&restartBut, RESTART_BT_X, RESTART_BT_Y,
	        "Restart", c_orange );
	// temporizadir
	clk_create_cron(&timer, TIMER_X, TIMER_Y,
		 TIMER_MINUTS, TIMER_SECS, LARGE_FONT, C_YELLOW, BACK_COLOR);
	// criação do relógio
	clk_create(&theClock, CLOCK_X, CLOCK_Y, LARGE_FONT, C_YELLOW, BACK_COLOR);
	
	// criação da área de visualização dos eventos de teclado
	mv_create(&kEventView, E_VIEWER_X, KE_VIEWER_Y, E_VIEWER_MAX_CHARS, 
						   MEDIUM_FONT, 
						   c_orange, c_dgray);
	
    // criação da área de visualização dos eventos de rato
	mv_create(&mEventView, E_VIEWER_X, ME_VIEWER_Y, E_VIEWER_MAX_CHARS, 
						   MEDIUM_FONT, 
						   c_orange, c_dgray);	
                           				   
	// criação dos contadores
	ct_create(&countUp, UP_X, COUNTER_Y, 0, "Up", MEDIUM_FONT);
	ct_create(&countLeft, LEFT_X, COUNTER_Y, 0, "Left", MEDIUM_FONT);
	ct_create(&countDown, DOWN_X, COUNTER_Y, 0, "Down", MEDIUM_FONT);
    ct_create(&countRight, RIGHT_X, COUNTER_Y, 0, "Right", MEDIUM_FONT);
	
	// apresentação inicial
    
    graph_text(E_VIEWER_X, KE_VIEWER_Y-30, c_gray, "Eventos de Teclado", MEDIUM_FONT);
	mv_show_clrtext(&kEventView, "To show key Events", c_gray, ALIGN_LEFT);
    
    graph_text(E_VIEWER_X, ME_VIEWER_Y-30, c_gray, "Eventos de Rato", MEDIUM_FONT);
    mv_show_clrtext(&mEventView, "To show mouse Events", c_gray, ALIGN_LEFT);
    
    graph_text(E_VIEWER_X, COUNTER_Y-30, c_gray, "Contadores de teclas de direcao", MEDIUM_FONT);
	ct_show(&countUp);
	ct_show(&countLeft);
	ct_show(&countDown);
	ct_show(&countRight);
    clk_show(&theClock);
	clk_show(&timer);
	bt_draw(&restartBut, BUTTON_RELEASED);
}
 

/**
 * função main
 */
int main() {
  
	graph_init2("Test Components", WINDOW_W, WINDOW_H);
	fill_background();
	create_components();
	
		
	graph_regist_key_handler(key_handler);
    graph_regist_mouse_handler(mouse_handler);
	graph_regist_timer_handler(timer_handler, TIMER_BASE);
	
	graph_start();
	 
}


