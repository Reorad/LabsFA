#include <stdio.h>
#include "T1.h"
#include "T2.h"
#include "T3.h"

TreeT1 T1;
TreeT2 *T2;
TreeT3 *T3;


int main(){

    initTreeFunc(&T1);
    int root = getRoot(&T1);
    // printf("root = %d \n", root);
    printf("Pretty PRINT T1 \n");
    PrettyPrintT1(root, &T1, 0);
    printf("\n");

    printf("Pretty PRINT T2 \n");
    T2 = convertT1toT2(T1.arr, T1.n);
    prettyPrintT2(T2);
    printf("\n");
    
    printf("Pretty PRINT T3 \n");
    T3 = ConvertT2toT3(T2);
    prettyPrintT3(T3);
    printf("\n");

    printf("Recursive Pree Order \n");
    RecursivePreeOrderT3(T3);
    printf("\n");
    printf("Iterative Pree Order \n");
    IterativePreeOrderT3(T3);
    printf("\n");
    dealocateT2(T2);
    dealocataT3(T3);
    T3 = NULL;
    T2 = NULL;
}
