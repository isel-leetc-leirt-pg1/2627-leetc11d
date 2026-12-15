#include "arrays.h"
#include "utils.h"
#include <stdio.h>
#include <stdbool.h>

// para usar a função time
#include <time.h>

 

// Constrói o array com valores aleatórios entre 1 e lim
void array_build(int a[], int size, int lim) {
    for (int i=0; i < size; ++i) {
        a[i] = random_range(0, lim);
    }
}

// Constrói o array ordenada com valores consecutivos entre 1 e size
void array_build_sorted(int a[], int size) {
    for (int i=0; i < size; ++i) {
        a[i] = i+1;
    }
}

void show_array(int a[], int size) {
    printf("[");
    // o resto...
    if (size > 0) {
        printf("%d", a[0]);
        for(int i=1; i < size; ++i) {
            printf(", %d", a[i]);
        }
    }
    
    printf("]\n");
    
}


typedef int (*SearchAlg)(int a[], int size, int to_find);

int test_search(int a[], int size, int to_find, SearchAlg searchAlg) {
	 
	int p;
	for(int i=0; i < 1000; ++i) {	
		p = searchAlg(a, size, to_find);
	}
	return p;
}
	
		

 
int main() {
	
	printf("Dimensão do array (de 100 a 1000000) ? ");
	
	int size;
	scanf("%d", &size); 
	printf("Size=%d\n", size);
	
    // array
	int v[size]; 
    
 
   
    printf("\tSequential Search-10\n");
    printf("\tBinary Search-11\n");
    printf("\tBubble Sort-1\n");
    printf("\tSelection Sort- 2\n");
    printf("\tInsertion Sort- 3\n");
    printf("\tQuick Sort- 4\n");
    printf("Algorithm (1-4, 10-11? ");
 
    int alg;
    scanf("%d", &alg);
    

    if (alg > 9) { // algoritmos de pesquisa
	 
	    array_build_sorted(v, size);
		long startTime = time(NULL);
		
		SearchAlg sa = (alg == 10) ? a_search :  a_bin_search;
		int p = test_search(v, size, v[size-1], sa);
		long testSeconds = time(NULL) - startTime;	
		if (p != -1) {
			printf("found at position %d in %ld seconds\n", p, testSeconds);
		}
		else {
			printf("fail after %ld seconds\n", testSeconds);
		}
		return 0;
	}
	
    // iniciar o gerador pseudo-aleatório
    random_init();
    array_build(v, size, 100);
	
	long startTime = time(NULL);
    switch(alg) { // algoritmos de ordenação
		case 1:
			printf("sorting with bubble sort...\n");
			a_bubble_sort(v, size);
			break;
		case 2:
			printf("sorting with selection sort...\n");
			a_selection_sort(v, size);
			break;
		case 3:
			printf("sorting with insertion sort...\n");
			a_insertion_sort(v, size);
			break;
		case 4:
			printf("sorting with quick sort...\n");
			a_quick_sort(v, size);
			break;
		default:
			printf("invalid sort algorithm\n");
			
	}
	long testSeconds = time(NULL) - startTime;
	
    if (a_is_sorted(v, size)) {
        printf("OK in %ld seconds!\n", testSeconds);
    }
    else {
        printf("FAIL after %ld seconds!\n", testSeconds);
    }
    return 0;
}

