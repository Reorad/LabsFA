#include <stdio.h>
#include "AVL.h"
#include "Profiler.h"

const bool DEMO_STATE = false;
const int DELETE_RUN = 1;
const int SEARCH_RUN = 0;

Profiler prf("OS Trees");

typedef struct Node{
    int dim;
    int key;
    Node *left, *right;

}Node;

Node *createNode(int val){
    Node *a = new Node;
    a->key = val;

    return a;
}

Node *BST(int *arr, int l, int r, Operation *cmp = NULL, Operation *ass = NULL) {
    
    if (l > r) {
        return NULL;
    }
    
    int mid = l + (r - l) / 2;
    Node *NEWNode = createNode(arr[mid]);
    
    NEWNode->dim = (r-l+1);
    if(ass != NULL){
        ass->count(2);
    }
    NEWNode->left = BST(arr, l, mid - 1, cmp, ass);   
    NEWNode->right = BST(arr, mid + 1, r, cmp , ass);
    if(ass != NULL){
        ass->count(2);
    }

    return NEWNode;
}

void dealocateBST(Node *T){

    // postorder 
    if(T==NULL) 
        return;
    
    dealocateBST(T->left);
    dealocateBST(T->right);
    delete(T);

}

// Os Search
Node *OSSelect(Node *root, int i, int Deletion = 0, Operation *cmp = NULL, Operation *ass = NULL){


    if(root == NULL) 
        return NULL;

    if(ass != NULL){
        ass->count();
    }

    int poz = 1;
    
    if(root->left != NULL){
        poz = root->left->dim + 1;
        if(ass != NULL){
            ass->count();
        }
    }
        
    
    if(Deletion == 1){
        if(ass != NULL){
            ass->count();
        }
        root->dim = root->dim-1;

    }
        
    if(cmp != NULL){
        cmp->count();
    }
    if(poz == i)
        return root;

    if(cmp != NULL){
        cmp->count();
    }
    if(poz > i){

        if(ass != NULL){
            ass->count();
        }
        return OSSelect(root->left,i, Deletion, cmp, ass);
    }
    else{
        if(ass != NULL){
            ass -> count();
        }
        return OSSelect(root->right,i-poz, Deletion, cmp, ass);
    }
}

// Os delete
void OsDelete(Node **T,int i, Operation *cmp = NULL, Operation *ass = NULL){
    
    Node *root = *T;
    Node *SearchElement = OSSelect(root,i, SEARCH_RUN, NULL, NULL);

    enum{LEAF_CASE, ONE_CHILD_CASE, TWO_CHILD_CASE};

    if(SearchElement == NULL){
        printf("Element doesnt exist \n");
        return;
    }
    
    SearchElement = OSSelect(root,i,DELETE_RUN, cmp, ass);
    // Case 1 : Leaf
    int caz = 0;

    // Setting case its similar to index checking so no comp 
    if(SearchElement->left == NULL && SearchElement -> right == NULL){
        caz = LEAF_CASE;
    }

    if((SearchElement -> left == NULL && SearchElement -> right != NULL) || 
        (SearchElement -> left != NULL && SearchElement -> right == NULL))
            caz = ONE_CHILD_CASE;
    
    if(SearchElement -> left != NULL && SearchElement -> right != NULL)
        caz = TWO_CHILD_CASE;
    
    Node *crt = root;
    Node *bfr = NULL;

    if(ass != NULL){
            ass -> count(2);
        }
    
    while(crt != SearchElement){
        
        if(cmp != NULL){
            cmp->count(); // for while loop
        }

        if(ass != NULL){
            ass -> count();
        }
        bfr = crt;

        if(cmp != NULL){
            cmp->count();
        }

        if(SearchElement->key < crt->key)
            crt = crt -> left;
        else
            crt = crt -> right;
        if(ass != NULL){
            ass -> count();
        }
        
    }
    if(cmp != NULL)
        cmp->count();

    switch(caz){
        case LEAF_CASE :{ 

            if(ass != NULL){
                ass -> count();
            }

            if(bfr == NULL){
                *T = NULL;
            }
            else 
            {   
                if(cmp != NULL){
                    cmp->count();
                }

                if(bfr->left == SearchElement){
                    bfr->left = NULL;
                }
                else {
                    bfr -> right = NULL;
            }
        }
            delete SearchElement;
            break;
            }
        
        case ONE_CHILD_CASE : {

            Node *CHILD ;

            if(ass != NULL){
                ass -> count();
            }

            if(SearchElement -> left != NULL){
                CHILD = SearchElement -> left;
            }
            else{
                CHILD = SearchElement -> right;
            }

            if(ass != NULL){
                ass->count();
            }
  
            if(bfr == NULL){
                *T = CHILD;
            }
            else
            {   if(cmp != NULL){
                    cmp->count();
                }

                if(bfr -> left == SearchElement ){
                    bfr->left = CHILD;
                }
                else{
                    bfr -> right = CHILD;
                }
            }

            delete SearchElement;
            break;

        }

        case TWO_CHILD_CASE :{

            if(ass != NULL){
                ass -> count();
            }

            Node *SuccParent = SearchElement;

            if(ass != NULL){
                ass -> count();
            }

            Node *Succ = SearchElement -> right;
            while(Succ -> left != NULL){
                if(ass != NULL){
                    ass -> count(3);
                }
                Succ->dim--;
                SuccParent = Succ; 
                Succ = Succ -> left;
            }

            if(ass != NULL){
                ass -> count();
            }
            // just swap key dont have to delete the key 
            SearchElement -> key = Succ -> key;

            if(cmp != NULL){
                cmp -> count();
            }

            // 
            if(SuccParent == SearchElement){

                if(ass != NULL){
                    ass -> count();
                }

                SuccParent -> right = Succ -> right;
            }
            else{

                if(ass != NULL){
                    ass -> count();
                }
                SuccParent -> left = Succ -> right;
            }
            delete Succ;
            break;
        }

    }

        


}

void PrettyPrint(Node *T, int level = 0){

    if(T==NULL)
        return;

    for(int i = 0; i<level; i++){
        printf("  ");
    }
    printf("%d(%d) \n", T->key, T->dim );
     PrettyPrint(T->left, level+1);
    PrettyPrint(T->right, level+1);

}

void DEMO(){

    int n = 10;
    int arr[n+1];
    arr[0] = -5;
    // FillRandomArray(arr+1,n,10,2500,true,ASCENDING);
    // 1... n 
    for(int i=1; i<=n; i++){
        arr[i] = i;
    }

    Node *Root = BST(arr,1,n);
    PrettyPrint(Root);
    
    for(int i=0; i<3; i++){
        // 0 indx not used
        // 1 indx used

        int rand_i = rand() % Root->dim + 1;
    
        Node *sel = OSSelect(Root, rand_i);
        printf("Selcted %d th element %d(%d) \n", rand_i, sel->key, sel -> dim);
        OsDelete(&Root, rand_i);
        PrettyPrint(Root);

    }

    dealocateBST(Root);
    Root = NULL;

}

void DEMO_AVL(){
    int DEBUG = 1;

    int n = 20+1;
    int arr[n];
    
    for(int i=0; i<n;i++){
        arr[i] = i;
    }
    AVLTree a(arr,n-1);
    a.Print();

   for(int j = 0; j<3; j++){
        int rand_indx = rand() % a.Size() + 1;
        AVLnode *sel = a.SelectFunc(rand_indx);
        printf("Selected Element %d -> ket %d with dim %d \n", rand_indx, sel->key, sel->dim);
        a.DeleteO(rand_indx);
        a.Print();
   }


    printf("\n");
    
}

void RunCasses(){

        for(int n=100; n <= 10000; n+= 100){

            int *arr = new int[n+1];
            for(int i=1; i<= n; i++){
                arr[i] = i;
            }
            arr[0] = -1;

            Operation cmp_build = prf.createOperation("OS Trees cmp build", n);
            Operation ass_build = prf.createOperation("OS Trees ass build", n);

            Operation cmp_select = prf.createOperation("OS Trees cmp select", n);
            Operation ass_select = prf.createOperation("OS Trees ass select", n);

            Operation cmp_delete = prf.createOperation("OS Trees cmp delete", n);
            Operation ass_delete = prf.createOperation("OS Trees ass delete", n);

            for(int test = 0; test < 100 ; test++){
            
                // OSTREE BUILD
                Node *OSTree = BST(arr,1,n, &cmp_build, &ass_build );
                
                // 5 test for select and Delete        

                for(int j=0; j<n;j++){
                    
                    int rand_i = rand() % OSTree -> dim + 1;
                    
                    OSSelect(OSTree, rand_i, 0, &cmp_select, &ass_select);
                    OsDelete(&OSTree, rand_i, &cmp_delete, &ass_delete);

                }
                
                dealocateBST(OSTree);
            

            }
            delete[] arr;
        }

        // Build
        prf.divideValues("OS Trees cmp build", 100);
        prf.divideValues("OS Trees ass build", 100);
        prf.addSeries("Total OS Trees BUILD", "OS Trees ass build", "OS Trees cmp build");
        
        // Select
        prf.divideValues("OS Trees cmp select", 100);
        prf.divideValues("OS Trees ass select", 100);
        prf.addSeries("Total OS Trees SELECT", "OS Trees ass select", "OS Trees cmp select");
        // Delete

        prf.divideValues("OS Trees cmp delete", 100);
        prf.divideValues("OS Trees ass delete", 100);
        prf.addSeries("Total OS Trees DELETE", "OS Trees ass delete", "OS Trees cmp delete");


        prf.createGroup("Build", "OS Trees cmp build", "OS Trees ass build");
        prf.createGroup("Comparisons", "OS Trees cmp delete", "OS Trees ass delete");
        prf.createGroup("Select", "OS Trees cmp select", "OS Trees ass select");

        prf.createGroup("AOStrees", "Total OS Trees DELETE", "Total OS Trees SELECT", "Total OS Trees BUILD" );
}


int main(){

    if(DEMO_STATE){
        DEMO();
        DEMO_AVL();
    }
    else{
       
        RunCasses();
        prf.showReport();

    }

}