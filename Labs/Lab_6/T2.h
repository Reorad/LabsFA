#ifndef T2_H
#define T2_H

#include "T1.h"

typedef struct TreeT2
{
    int val;
    struct TreeT2 *children[MAXN];
    int child_mem;
    
}TreeT2;

TreeT2 *create_node(int val){

    TreeT2 *t = new TreeT2;
    t->child_mem = 0;
    t->val = val;
    return t;
}

TreeT2 *convertT1toT2(int *arr, int n){

    TreeT2 **nodes = new TreeT2*[n+1];
    for(int i=1; i<n ; i++){
        nodes[i] = create_node(i);
        // printf("%d ", nodes[i]->val);
    }
    
    TreeT2 *root = NULL;
    for(int i=1;i<n;i++){
        if(arr[i] == -1){
            root = nodes[i];
        }
        else{
            TreeT2 *p  = nodes[arr[i]];
            p->children[p->child_mem] = nodes[i];
            p->child_mem++;
        }
    }

    delete[] nodes;
    return root;
    
}


void dealocateT2(TreeT2 *T){
    if(T==NULL){
        return;
    }
    // parucrgem fiecare copil
    for(int i=0; i<T->child_mem;i++){

        // Apelam sa coboram pana la fiecare copil 
        dealocateT2(T->children[i]);

    }
    // ajungem la un copil care nu mai are copii e frunza gen 
    // acuma gen stergem nu capul gen ci fiecare copil abia la final
    if(T != NULL)
        delete(T);
}

void prettyPrintT2(TreeT2 *T, int level = 0){
    if(T==NULL)
        return;
    
    // if(level == 0){
    //     printf("PrettyPrint2 \n");
    // }

    for(int i=0; i<level;i++){
        printf("   ");
    }
    printf("%d \n", T->val);

    for(int i=0; i< T->child_mem; i++){
        prettyPrintT2(T->children[i], level+1);
    }

}

#endif