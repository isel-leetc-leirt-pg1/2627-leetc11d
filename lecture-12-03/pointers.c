#include <stdio.h>

typedef struct point {
    int x, y;
} Point;

void point_incx(Point *p) {
    //(*p).x++;
    p->x++;
}


void bad_exchange(int i1, int i2) {
    int tmp;
    tmp = i1;
    i1 = i2;
    i2 = tmp;
}


/**
 * A função exchange recebe os endereços (ponteiros) de dois inteiros
 * e troco o conteúdo dos inteiros apontados
 * 
 * Ver a sua utilização abaixo, na função main
 */
void exchange(int *i1, int *i2) {
    int tmp;
    tmp = *i1;
    *i1 = *i2;
    *i2 = tmp;
}

int main() {
    Point p1 = { .x = 3, .y = 5 };

    point_incx(&p1);

    printf("p1=(%d,%d)\n", p1.x, p1.y);
    int a = 3;

    // declaração da variável "pa", ponteiro para inteiro,
    // iniciada com o endereço da variável "a"
    //int *pa = &a;

    //*pa = 5;

    // observação dos valores e ponteiros
    printf("o valor de a é %d e o seu endereço é %p\n", a, &a);
    //printf("o valor de pa é %p e o endereço de pa é %p\n", pa, &pa);

    int b = 7;

    // chamada da função exchange
    exchange(&a, &b);
    printf("a=%d, b=%d\n", a, b);


    // o nome dos arrays representam o ponteiro para o primeiro elemento,
    // como se vê nos resultados apresentados com o printf abaixo 
    int v[] = {5, 9};

    printf("v[0]=%d, &v[0]=%p, &v[1]=%p, v=%p\n", v[0], &v[0], &v[1], v);
    return 0;
}
