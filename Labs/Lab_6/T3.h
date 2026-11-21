#ifndef T3_H
#define T3_H

#include "T2.h"
#include <stdlib.h>

typedef struct Tree{

    int Val;
    Tree *left_child;
    Tree *right_sibling;

}TreeT3;

TreeT3 *createNode3(int val){
    TreeT3 *crt = new Tree;
    crt->Val = val;
    crt->left_child = NULL;
    crt->right_sibling = NULL;
    return crt;
}


TreeT3 *ConvertT2toT3(TreeT2 *T){
    if(T==NULL) 
        return NULL;
    TreeT3 *R3 = createNode3(T->val); 
    TreeT3 *leftBro = NULL;

    for(int i=0; i<T->child_mem; i++){
        if(i==0){
            R3->left_child = ConvertT2toT3(T->children[i]);
            leftBro = R3->left_child;
        }
        else{
            leftBro -> right_sibling = ConvertT2toT3(T->children[i]);
            leftBro = leftBro ->right_sibling; 
        }
    }
    return R3;
}

void prettyPrintT3(TreeT3 *T, int level = 0){
    
    if(T==NULL){
        return;
    }
    for(int i=0;i<level;i++){
        printf("   ");
    }
    printf("%d\n", T->Val);
    prettyPrintT3(T->left_child, level + 1);
    prettyPrintT3(T->right_sibling, level);

}

void IterativePreeOrderT3(TreeT3 *T){

        TreeT3 *curr = T;
        while (curr != NULL)
        {
            // go as much as possible left then go right
             
            if(curr->left_child == NULL){
                printf("%d ", curr->Val);
                curr = curr -> right_sibling;
            }
            
            else{
                TreeT3 *pre = curr -> left_child;    
                while(pre->right_sibling != NULL && pre->right_sibling != curr)
                    pre = pre->right_sibling;
                if(pre->right_sibling == NULL){
                    printf("%d ", curr->Val);
                    pre -> right_sibling = curr;
                    curr = curr -> left_child;
                }
                else{
                    pre -> right_sibling = NULL;
                    curr = curr -> right_sibling;
                }

            }
        }
        
}

void RecursivePreeOrderT3(TreeT3 *T){
    if(T==NULL){
        return;
    }
    printf("%d ", T->Val);
    RecursivePreeOrderT3(T->left_child);
    RecursivePreeOrderT3(T->right_sibling);
}


void dealocataT3(TreeT3 *T){
    
    if(T==NULL)
        return;
    dealocataT3(T->right_sibling);
    dealocataT3(T->left_child);
    
    delete T;
}

#endif
