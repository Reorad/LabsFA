#include <stdio.h>
#include <stdlib.h>
#include "dfs.h"

class Graf
{

private:
    Graph *gf;

    void initGraph(Graph *gf, int n)
    {
        gf = new Graph;
        gf->nrNodes = n;

        for (int i = 0; i < n; i++)
        {
            Node *node = new Node;
            gf->v.push_back(node);
            gf->v[i]->adjSize = 0;
            gf->v[i]->color = COLOR_WHITE;
            gf->v[i]->key = i;
        }
    }

    void addEdge(Graph *gf, int x, int y)
    {

        if (x < gf->nrNodes && y < gf->nrNodes && x >= 0 && y >= 0)
        {
            gf->v[x]->adjSize++;
            gf->v[x]->adj.push_back(gf->v[y]); // x -> y  muchie, lista de adj x : se adauga nodul y
        }
        else
        {
            printf("Failed one of edge its not in Graph\n");
            // to do allocator ?
        }
    }

    void deleteGraph(Graph *gf)
    {
        for (int i = 0; i < gf->nrNodes; i++)
        {
            delete gf->v[i];
        }
        gf->v.clear();
        gf->nrNodes = 0;

        delete gf;
        gf = nullptr;
    }

public:
    // Create a graph with n nodes
    Graf(int n)
    {
        initGraph(this->gf, n);
    }

    void wrapperAddEdge(int x, int y)
    {
        addEdge(this->gf, x, y);
    }

    void wrapperDFS()
    {
        dfs(this->gf);
    }

    ~Graf()
    {
        deleteGraph(this->gf);
    }
};

/**
 * DEMO GRAPH
 *
 * 1 --> 2 <---- 4
 * |   / |
 * |  /  |
 * | /   |
 * |<    |
 * 0     3
 *
 *
 *
 */

void demoAllocateGraph()
{
    Graf a(5);
    a.wrapperAddEdge(1, 0);
    a.wrapperAddEdge(1, 2);
    a.wrapperAddEdge(2, 0);
    a.wrapperAddEdge(2, 3);
    a.wrapperAddEdge(4, 2);

    a.wrapperDFS();
}

int main()
{
}