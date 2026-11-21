#ifndef T1_H
#define T1_H

#include <stdio.h>

static inline const int MAXN = 100;

typedef struct{

    int arr[100];
    int n;

}TreeT1;

// T {2,7,5,2,7,7,−1,5,2}

void initTreeFunc(TreeT1 *t){

    t->n = 10;
    t->arr[0] = -3;
    t->arr[1]=2;
    t->arr[2]=7;
    t->arr[3]=5;
    t->arr[4]=2;
    t->arr[5]=7;
    t->arr[6]=7;
    t->arr[7]=-1;
    t->arr[8]=5;
    t->arr[9]=2;
}

int getRoot(TreeT1 *t){
    for(int i=0; i<t->n;i++){
        if(t->arr[i]==-1)
            return i;
    }
    return -1;
}

void PrettyPrintT1(int root, TreeT1 *t, int level){

    for(int i=0;i<level;i++){
        printf("   ");
    }
    printf("%d \n", root);

    for(int i=0; i<t->n ;i++){
        if(t->arr[i] == root){
            PrettyPrintT1(i, t, level + 1);
        }
    }
    
}


#endif