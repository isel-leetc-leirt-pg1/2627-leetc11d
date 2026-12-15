
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "arrays.h"


/**
 * Descrição:
 *    remove o valor "to_remove" do array "vals"
 *    Nesta versão assume-se que a ordem dos valores no array não se pode alterar
 * Retorna:
 *    true se o valor foi removido
 *    false caso o valor não exista no array
 */
bool a_remove_ordered(int vals[], int size, int to_remove) {
  // TO IMPLEMENT
  return false;
}


/**
 * Descrição:
 *    Procura o valor "v" no array "nums"
 * Retorna:
 *    a posição onde o valor foi encontrado
 *    -1 caso o valor não exista no array
 */ 
int a_search(int nums[], int size, int v) {
    for(int i= 0; i < size; i++) {
        if (nums[i] == v) return i;
    }
    return -1;
}


/**
 * Descrição:
 *      Procura o valor "to_find" no array "vals", de dimensão "size", usando o algoritmo da pesquisa dicotómica (ou binária)
 *      Neste método o array original é "partido" ao meio e o elemento central é comparado
 *      com a valor a encontrar. Se o elemento do meio não corresponde ao valor a aencontrar então
 *      continua-se a pesquisa na metade inferior ou superior, consoante o elemento a encontrar seja inferior
 *      ou superior ao elemento do "meio"
 * Retorno:
 *    a posição onde o valor foi encontrado,
 *    ou -1 caso o valor "to_find" não exista no array
 */
int a_bin_search(int vals[], int size, int to_find) {
   int li = 0, ls = size -1;
   
   while(li <= ls) {
	   int pm = (li + ls) /2;
	   if (vals[pm] > to_find) {
		   ls = pm -1;
	   }
	   else if (vals[pm] < to_find) {
		   li = pm +1;
	   }
	   else {
		   return pm;
	   }
   }
   return -1;
}


/**
 * Descrição:
 *  Ordena um array de inteiros usando o algoritmo de Position Sort:
 *  Procura-se o maior elemento que troca de posição com o último elemento
 *  Faz-se o mesmo para todos os subarrays consecutivos
 * Retorno:
 *  Nada
 */ 
void a_selection_sort(int vals[], int size) {
    for(int i = size -1; i > 0; --i) {
		int maior = vals[0], pmaior = 0;
		for(int j = 1; j <= i; j++) {
			if ( vals[j] > maior) {
				maior = vals[j];
				pmaior = j;
			}
		}
		vals[pmaior] = vals[i];
		vals[i] = maior;
	}
}


/**
 * Descrição:
 *  Ordena um array de inteiros usando o algoritmo de Selection Sort:
 *  Cada sucessivo elemento é deslocado para a sua correta posição
 * Retorno:
 *  Nada
 *  
 */   
void a_insertion_sort(int vals[], int size) {
   // TO_IMPLEMENT 
}

/**
 * Descrição:
 *  Ordena um array de inteiros usando o algoritmo de Bubble Sort:
 *  Em cada iteração determina-se o maior comparando os dois elementos adjacentes
 * Retorno:
 *  Nada
 *  
 */ 
void a_bubble_sort(int vals[], int size) {
	 for(int i = size -1; i > 0; --i) {
		bool troca = false;
		for(int j = 0; j < i; j++) {
			if ( vals[j] > vals[j + 1]) {
				 // trocar os dois elementos
				 int tmp = vals[j];
				 vals[j] = vals[j+1];
				 vals[j+1] = tmp;
				 troca = true;
			}
		}
		if (!troca) return;
		 
	} 
}

/**
 * Retorna true se o array estiver ordenado por ordem crescente
 */
bool a_is_sorted(int a[], int size) {
    for(int i = 0; i < size - 1; ++i) {
        if (a[i] > a[i+1]) return false;
    }
    return true;
}


int cmp_int(const void *v1, const void *v2) {
    int i1 = *((int *) v1);
    int i2 = *((int *) v2);
    return i1 - i2;
}

/**
 * Descrição:
 *  Ordena um array de inteiros usando o algoritmo QuickSort implementado na biblioteca de C
 * Retorno:
 *  Nada
 *  
 */ 
void a_quick_sort(int vals[], int size) {
    qsort(vals, size, sizeof(int), cmp_int);
}
















