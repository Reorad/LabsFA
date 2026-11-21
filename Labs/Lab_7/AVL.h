#ifndef _AVL_H
#define _AVL_H

#include <stdio.h>
#include <math.h>

enum{LL,LR,RR,RL, BALANCED};

int maxim(int a, int b){
    if(a>b){
        return a;
    }
    return b;
}

typedef struct AVLnode{
    int dim;
    int key;
    int height;
    int bf;
    AVLnode *left, *right;

}AVLnode;

struct unbalanceNodeAVL{

    AVLnode *node;
    AVLnode *parent;
    int caz;
};

class AVLTree{


    private :

        AVLnode *root;

        // Getter functions

        int getHeight(AVLnode *root){
            if(root != nullptr)
                return root->height;
            return -1;
        }

        int getDim(AVLnode *root){
            if(root != nullptr)
                return root->dim;
            return 0;
        }

        int getKey(AVLnode *root){

            if(root != nullptr)
                return root->key;
            return 0;
        }

        int getBalanceFactor(AVLnode *root){
            if(root != nullptr)
                return root->bf;
            return 0;
        }

        // Updating struct members just one node 

        void Update(AVLnode *root){
            if(root == nullptr)
                return;
            
            root->height = 1 + maxim(getHeight(root->left), getHeight(root->right));
            root->dim = 1 + getDim(root->left) + getDim(root->right);
            root -> bf = getHeight(root->left) - getHeight(root->right);
        }

        // Printing 

        void PrettyPrint(AVLnode *T, int level = 0){

            if(T==nullptr)
                return;

            for(int i = 0; i<level; i++){
                printf("     ");
            }
            printf("%d(%d) and bf : (%d) \n", T->key, T->dim, T->bf );
            PrettyPrint(T->left, level+1);
            PrettyPrint(T->right, level+1);

        }

        // Insert

        int getCase(AVLnode *unbalancedRoot){

            if(abs(unbalancedRoot->bf) <= 1){
                return BALANCED;
            }

            if(unbalancedRoot->bf > 1){
                
                if(unbalancedRoot -> left -> bf >= 0){
                    return LL;
                }
                else{
                    return LR;
                }
            }
            else{

                if(unbalancedRoot->right->bf <= 0){
                    return RR;
                }
                else{
                    return RL;
                }

            }
            // NUSH daca poate intra aici da gen in caz de orice
            return BALANCED;
        }

        void printUnbalanced(unbalanceNodeAVL *crt){
            if(crt->node == nullptr){
                printf("Balanced \n");
            }
            else{

                int caz = crt->caz;
                AVLnode *x = crt->node;
                AVLnode *y;
                AVLnode *z;
                printf("Node that is Unbalanced : %d (%d) ", crt->node->key, crt->node->bf );
                switch (caz)
                    {
                    case LL:
                        printf("LL unbalanced \n");

                        y = x->left;
                        z = y->left;
                        printf("      %d \n ", x->key);
                        printf("   %d \n ", y->key);
                        printf("%d \n ", z->key);

                        break;
                    case LR :
                        printf("LR unbalanced \n");
                        y = x->left;
                        z = y->right;
                        printf("     %d \n ", x->key);
                        printf("  %d  \n ", y->key);
                        printf("     %d \n ", z->key);

                        break;
                    case RR :
                        printf("RR unbalanced \n");
                        y = x->right;
                        z = y->right;
                        printf("%d \n ", x->key);
                        printf("   %d \n ", y->key);
                        printf("     %d \n ", z->key);

                        break;
                    case RL :
                        printf("RL unbalanced \n");
                        y = x->right;
                        z = y->left;
                        printf("%d \n ", x->key);
                        printf("    %d \n ", y->key);
                        printf("%d \n ", z->key);

                        break;
                    default:
                        break;
                    }
            }
        }
        

        void UpdateRec(AVLnode *root){

            if(root==nullptr)
                return;

            UpdateRec(root->left);
            UpdateRec(root->right);
            Update(root);

        }


        // Rotations
        // Fixes LL
        void RightRotate(unbalanceNodeAVL *node){
            AVLnode *x = node->node;
            AVLnode *y = x->left;
            AVLnode *parent = node->parent;

            x->left = y->right;
            if(parent == nullptr){
                this->root = y;
            }
            else if(parent->right == x){
                parent->right = y;
            }
            else{
                parent->left = y;
            }
            y->right = x;

            Update(x);
            Update(y);
        }

        // Fixes RR
        void LeftRotate(unbalanceNodeAVL *node){
            AVLnode *x = node->node;
            AVLnode *y = x->right;
          
            AVLnode *parent = node->parent;
            x->right = y->left;
            if(parent == nullptr){
                this->root = y;
            }
            else if(parent->right == x){
                parent->right = y;
            }
            else{
                parent->left = y;
            }
            y->left = x;
            Update(x);
            Update(y);
        }

        // Fixes RL
        void RLRotate(unbalanceNodeAVL *node){
            AVLnode *x = node->node;
            AVLnode *y = x->right;
            AVLnode *z = y->left;
            AVLnode *parent = node->parent;

            x-> right = z -> left;
            y-> left = z-> right;

            if(parent == nullptr){
                this->root = z;
            }
            else if(parent -> left == x){
                parent->left = z;
            }
            else{
                parent->right = z;
            }
            z->left = x;
            z->right = y;
            Update(x);
            Update(y);
            Update(z);
        }

        // Fixes LR
        void LRRotate(unbalanceNodeAVL *node){
            AVLnode *x = node->node;
            AVLnode *y = x->left;
            AVLnode *z = y->right;
            AVLnode *parent = node->parent;

            x-> left = z -> right;
            y-> right = z-> left;

            if(parent == nullptr){
                this->root = z;
            }
            else if(parent -> left == x){
                parent->left = z;
            }
            else{
                parent->right = z;
            }
            z->left = y;
            z->right = x;

            Update(x);
            Update(y);
            Update(z);
            
        }

        void REBALANCE(unbalanceNodeAVL *node, int DEBUG = 1){

            switch(node->caz)
            {   case RR :
                    if(DEBUG == 1){
                        printf("RR imbalance -> Left Rotate \n");
                    }
                    LeftRotate(node);
                    break;
                case LL :
                    if(DEBUG == 1){
                        printf("LL imbalance -> Right Rotate \n");
                    }
                    RightRotate(node);
                    break;

                case LR : 
                    if(DEBUG == 1){
                        printf("LR imbalance -> Left Rotate then Right Rotate \n");
                    }
                    LRRotate(node);
                    break;

                case RL : 
                    if(DEBUG == 1){
                        printf("RL imbalance -> Right Rotate then Left Rotate \n");
                    }
                    RLRotate(node);
                    break;

                default :
                    break;
                }
        }

        void BalancePath(AVLnode **path, int indxEndPATH, int DEBUG = 1 ){

            if(DEBUG){
                PrettyPrint(this->root);
            }

            for(int end = indxEndPATH; end >= 0; end--){

                Update(path[end]);

                if(getCase(path[end]) != BALANCED){
                    
                    

                    unbalanceNodeAVL nod;
                    nod.node = path[end];
                    if(end == 0){
                        nod.parent = nullptr;
                    }
                    else{
                        nod.parent = path[end-1];
                    }
                    nod.caz = getCase(path[end]);
                    
                    if(DEBUG == 1){
                        printf("Unbalanced Node %d \n", nod.node->key);
                        printUnbalanced(&nod);
                        PrettyPrint(this->root);
                    }
                    REBALANCE(&nod,DEBUG);
                    if(DEBUG == 1){
                        PrettyPrint(this->root);
                    }
                }

            }

        }

        void InsertNode(int key, int DEBUG = 1){

            AVLnode *start= this->root;
            AVLnode *InserNode = createNode(key);
            if(start == nullptr){
                this->root = InserNode;
                return;
            }
            
            int k=0;
            AVLnode *path[100]; // 2 is prop enough buuut why not 10 more space since 1000 that means O(h) == 100 and h = log 2 n => n = 2 ^100 kinda imposible
            path[k] = start;
            k++;

            while(start != nullptr){
                // go left till you head a free position
                if(InserNode -> key >= start->key && start -> right != nullptr ){
                    start = start->right;
                    path[k] = start;
                    k++;
                }
                // go right till you find a free pos
                else if(InserNode -> key <= start->key && start -> left != nullptr){
                    start = start -> left;
                    path[k] = start;
                    k++;
                }
                // found one so break
                else
                    break;

            }
            if(start->key > InserNode -> key){
                start->left = InserNode;
                path[k] = InserNode;
            }
            else{
                start->right = InserNode;
                path[k] = InserNode;
            }

            // now we have to goo from k th element back to start and update each O(k) and if we find rotate 
            // one rotate 

            // soo k is where we find inserted element not Balanced
            BalancePath(path, k, DEBUG);
            

        }

        // Os Select
        
        AVLnode *OSAvlSelecet(AVLnode *root, int i){
            
            if(root == nullptr) 
                return nullptr;
            
            int poz = 1;
    
            if(root->left != nullptr){
                poz = getDim(root->left) + 1;
            }
            if(poz == i)
                return root;
            
            if(poz > i){
                return OSAvlSelecet(root->left,i);
            }
            else{
                return OSAvlSelecet(root->right,i-poz); 
            }
        }

        // Delete

        enum{noChild, oneChild, twoChild, noDeletion};

        int deleteCase(AVLnode *node){
            enum {noC,hasC};
            if(node == nullptr)
                return noDeletion;
            int left = hasC;
            int right = hasC;
            
            if(node->left == nullptr){
                left = noC;
            }
            if(node->right == nullptr){
                right = noC;
            }

            if(left == noC && right == noC ){
                return noChild;
            }
            if(left == hasC && right == hasC ){
                return twoChild;
            }

            return oneChild;

        }

        void DeleteOS(int rankI, int DEBUG = 1){

            AVLnode *crt = this->root;
            AVLnode *parent = nullptr;

            AVLnode *SearchElement = OSAvlSelecet(this->root, rankI);
            if(SearchElement == nullptr){
                printf("Element not found\n");
                return;
            }

            int getCaseDel = deleteCase(SearchElement);

            AVLnode *path[100];
            int k = 0;
            path[k] = crt;
            k++;

            // get Parent of SearchElement

            while(crt != SearchElement){
                parent = crt;
                
                if(SearchElement -> key < crt -> key) // go left
                {
                    crt = crt->left;
                    path[k] = crt;
                    k++;
                }
                else
                {
                    crt = crt -> right;
                    path[k] = crt;
                    k++;
                }
            }

            switch (getCaseDel)
            {
                case noChild:{
                    
                    // means its ROOT alone I guess bro
                    if(parent == nullptr){
                        this->root = nullptr;
                    }
                    else{

                    
                        if(parent->left == SearchElement){
                            parent->left = nullptr;
                        }
                        else{
                        parent->right = nullptr;
                        }
                    }   
                    delete SearchElement;
                    break;
                    }
                case oneChild : {
                    AVLnode *child;
                    if(SearchElement -> left != nullptr){
                        child = SearchElement -> left;
                    }
                    else{
                        child = SearchElement -> right;
                    }
                    // its a root with just one child 
                    if(parent == nullptr){
                        this->root = child;
                    }
                    else{

                        if(parent->left == SearchElement){
                            parent->left = child;
                        }
                        else{
                            parent->right = child;
                        }

                    }

                    delete SearchElement;
                    break;
                    }
                case twoChild :{
                    
                    AVLnode *succParent = SearchElement;
                    // go right 
                    AVLnode *succ = succParent -> right;
                    path[k] = succ;
                    k++;
                    // go max left to find succesor
                    while(succ -> left != nullptr){
                        succParent = succ;
                        succ = succ -> left;
                        path[k] = succ;
                        k++;
                    }
                    // just swap key why bother with adress swapping 
                    SearchElement -> key = succ -> key;

                    // means we couldnt go left soo 
                    if(succParent == SearchElement){
                        succParent -> right = succ -> right;
                    }
                    else{
                        succParent -> left = succ -> right;
                    }
                    delete succ;
                    break;
                }
                default:
                    break;
                }

                BalancePath(path, k-2, DEBUG);


        }

        // Building AVL tree
        AVLnode *createNode(int val){

            AVLnode *node = new AVLnode;
            node->key = val;
            node->dim = 1;
            node->bf = 0;
            node->height = 0;
            node->left = nullptr;
            node->right = nullptr;

            return node;
        }

        AVLnode *helperFunction(int *arr, int l , int r){

            if(l > r){
                return nullptr;
            }

            int median = l + (r - l ) /2;
            AVLnode *root = createNode(arr[median]);
            root->left = helperFunction(arr,l, median - 1);
            root->right = helperFunction(arr,median + 1, r );
            // Update after we knoew children
            Update(root);
            return root;
        }

        AVLnode *CreateAVLTree(int *arr, int n){

            if(arr == nullptr || n<= 0){
                return nullptr;
            }
            return helperFunction(arr,1,n);
        } 

        void dealocateAVLTree(AVLnode *root){
        
        if(root == nullptr){
                return;
            }

            dealocateAVLTree(root->left);
            dealocateAVLTree(root->right);
            
            delete root;

        }



        public : 

            AVLTree(int *arr, int n){
                this->root = CreateAVLTree(arr,n);
            } 

            void Print(){
                PrettyPrint(this->root);
            }
            
            AVLnode *SelectFunc(int i){
                return OSAvlSelecet(this->root, i);
            }

            void InsertTry(int key, int DEBUG = 1 ){
                InsertNode(key, DEBUG);
            }

            int Size(){
                return (getDim(this->root));
            }

            void DeleteO(int rankI, int DEBUG = 1){
                DeleteOS(rankI, DEBUG);
            }

            AVLnode *getRoot(){
                return this->root;
            }

            ~AVLTree(){
                dealocateAVLTree(this->root);
            }
};











#endif