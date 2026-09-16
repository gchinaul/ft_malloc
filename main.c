#include "malloc.h"
#include <string.h>
#include <stdio.h>
#include <assert.h>

int main(void) {
    printf("========================================\n");
    printf("1. TEST DES ALLOCATIONS (TINY, SMALL, LARGE)\n");
    printf("========================================\n");
    
    char *tiny = malloc(64);      // TINY (<= 992 octets)
    char *small = malloc(4000);   // SMALL (<= 128 Ko)
    char *large = malloc(200000); // LARGE (> 128 Ko)

    assert(tiny != NULL);
    assert(small != NULL);
    assert(large != NULL);

    strcpy(tiny, "Hello TINY !");
    strcpy(small, "Hello SMALL !");
    strcpy(large, "Hello LARGE !");

    printf("tiny  : %s\n", tiny);
    printf("small : %s\n", small);
    printf("large : %s\n", large);

    // init memory
    show_alloc_mem();

    printf("\n========================================\n");
    printf("2. TEST DE CALLOC (Initialisation à 0)\n");
    printf("========================================\n");
    
    int *array = calloc(50, sizeof(int));
    assert(array != NULL);
    
    // 0
    for (int i = 0; i < 50; i++) {
        assert(array[i] == 0);
    }
    printf("calloc validé : les 50 entiers sont à 0.\n");
    show_alloc_mem();

    printf("\n========================================\n");
    printf("3. TEST DE REALLOC (Agrandissement)\n");
    printf("========================================\n");
    
    tiny = realloc(tiny, 512);
    assert(tiny != NULL);
    strcat(tiny, " -> Agrandissement reussi sans perdre les donnees !");
    printf("tiny realloc : %s\n", tiny);

    show_alloc_mem();

    printf("\n========================================\n");
    printf("4. TEST DE REALLOCF\n");
    printf("========================================\n");
    
    char *rf = malloc(100);
    assert(rf != NULL);
    rf = reallocf(rf, 1024);
    assert(rf != NULL);
    printf("reallocf effectue avec succes.\n");

    printf("\n========================================\n");
    printf("5. LIBERATION PARTIELLE (FREE)\n");
    printf("========================================\n");
    
    free(small);
    free(array);
    free(rf);

    //  'tiny' and 'large'
    show_alloc_mem();

    printf("\n========================================\n");
    printf("6. LIBERATION TOTALE\n");
    printf("========================================\n");
    
    free(tiny);
    free(large);

    // 0 bytes
    show_alloc_mem();

    printf("\n========================================\n");
    printf("7. TEST DU BONUS : SHOW_ALLOC_MEM_EX\n");
    printf("========================================\n");
    
    char *p1 = malloc(128);
    char *p2 = malloc(256);
    char *p3 = malloc(512);

    free(p2);

    show_alloc_mem_ex();

    free(p1);
    free(p3);

    printf("\n✨ Tous les tests ont ete passes avec succes !\n");
    return (0);
}