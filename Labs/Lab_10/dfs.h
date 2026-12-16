#ifndef DFS_H
#define DFS_H

#include <vector>

typedef struct _Node
{
    int adjSize;
    std::vector<_Node*> adj;
    int color;
    int key;
} Node;

typedef struct _NodeDFS
{   
    _NodeDFS *parent;
    std::vector<_NodeDFS*> children;
    int key;
} NodeDFS;

typedef struct
{
    int nrNodes;
    std::vector<Node*> v;
} Graph;

enum
{
    COLOR_WHITE,
    COLOR_GRAY,
    COLOR_BLACK
};

void dfs_visit(Node *u)
{
    u->color = COLOR_GRAY;

    for (int i = 0; i < u->adjSize; i++)
    {
        Node *v = u->adj[i];
        if (v->color == COLOR_WHITE)
        {
            dfs_visit(v);
        }
    }

    u->color = COLOR_BLACK;

}

void dfs(Graph *gf)
{   
    std::vector<NodeDFS*> roots;

    for (int i = 0; i < gf->nrNodes; i++)
    {
        gf->v[i]->color = COLOR_WHITE;
    }


    for (int i = 0; i < gf->nrNodes; i++)
    {
        if (gf->v[i]->color == COLOR_WHITE)
        {
            dfs_visit(gf->v[i]);
        }
    }
}

#endif