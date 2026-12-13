#include <stdio.h>
#include <algorithm>
#include <vector>
#include "Profiler.h"

Profiler prf("ceva graphs");

const bool DemoState = true;

struct node
{
    int parent;
    int rank;
};

struct edge
{
    int x, y;
    int weight;
};

bool compareEdges(const edge &a, const edge &b)
{
    return a.weight < b.weight;
}

class Kruskall
{

private:
    std::vector<node> NodeArr;
    std::vector<edge> Edges;

    // MakeSet Union FindSet
    void MakeSet(std::vector<node> &arr, int i, Operation *Ops = nullptr)
    {
        arr[i].parent = i;
        arr[i].rank = 1;

        if (Ops != nullptr)
        {
            Ops->count(2);
        }
    }

    int FindSet(std::vector<node> &arr, int i, Operation *Ops = nullptr)
    {
        if (Ops != nullptr)
        {
            Ops->count();
        }
        if (arr[i].parent == i)
            return i;

        if (Ops != nullptr)
        {
            Ops->count();
        }
        arr[i].parent = FindSet(arr, arr[i].parent, Ops);
        return arr[i].parent;
    }

    bool Union(std::vector<node> &arr, int i, int j, Operation *Ops_Union = nullptr, Operation *Ops_FindSet = nullptr)
    {
        // if (Ops_Union != nullptr)
        // {
        //     Ops_Union->count(2);
        // }
        int pi = FindSet(arr, i, Ops_FindSet);
        int pj = FindSet(arr, j, Ops_FindSet);

        if (Ops_Union != nullptr)
        {
            Ops_Union->count();
        }
        if (pi == pj)
            return false;

        if (Ops_Union != nullptr)
        {
            Ops_Union->count();
        }
        if (arr[pi].rank < arr[pj].rank)
        {
            arr[pi].parent = pj;
            if (Ops_Union != nullptr)
            {
                Ops_Union->count();
            }
        }
        else
        {
            if (Ops_Union != nullptr)
            {
                Ops_Union->count();
            }
            if (arr[pi].rank == arr[pj].rank)
            {
                arr[pi].parent = pj;
                arr[pj].rank++;

                if (Ops_Union != nullptr)
                {
                    Ops_Union->count(2);
                }
            }
            else
            {
                arr[pj].parent = pi;
                if (Ops_Union != nullptr)
                {
                    Ops_Union->count();
                }
            }
        }
        return true;
    }

    std::vector<edge> Krusckall(std::vector<node> &arr, std::vector<edge> &arr_edges, Operation *Ops_MakeSet = nullptr, Operation *Ops_FindSet = nullptr, Operation *Ops_Union = nullptr)
    {

        for (int i = 0; i < arr.size(); i++)
        {
            MakeSet(arr, i, Ops_MakeSet);
        }

        std::sort(arr_edges.begin(), arr_edges.end(), compareEdges);

        std::vector<edge> SpanningTreeProtocol;
        int k = 0;

        for (int i = 0; i < arr_edges.size() && k < arr.size() - 1; i++)
        {
            if (Union(arr, arr_edges[i].x, arr_edges[i].y, Ops_Union, Ops_FindSet))
            {
                SpanningTreeProtocol.push_back(arr_edges[i]);
                k++;
            }
        }

        return SpanningTreeProtocol;
    }

    void PrintNodes(const std::vector<node> &NodeARRAY)
    {

        for (int i = 0; i < NodeARRAY.size(); i++)
        {
            printf("%d with parent %d and rank %d \n", i, NodeARRAY[i].parent, NodeARRAY[i].rank);
        }
    }

    void PrintGroups(const std::vector<node> &NodeARRAY)
    {
        int n = NodeARRAY.size();
        std::vector<std::vector<int>> SETS(n);

        for (int i = 0; i < n; i++)
        {
            // walk up to the root without changing the tree
            int root = i;
            while (NodeARRAY[root].parent != root)
                root = NodeARRAY[root].parent;
            SETS[root].push_back(i);
        }

        for (int i = 0; i < n; i++)
        {
            if (!SETS[i].empty())
            {
                printf("Root %d : { ", i);
                for (int x : SETS[i])
                    printf("%d ", x);
                printf("}\n");
            }
        }
    }

    void PrintEdges(const std::vector<edge> &thatEdges)
    {
        for (const edge &v : thatEdges)
        {
            printf("Edge is between node %d and %d with cost %d \n", v.x, v.y, v.weight);
        }
    }

    void addEdge(std::vector<edge> &arr, int x, int y, int cost)
    {
        arr.push_back({x, y, cost});
    }

    // DEMO Kruskall

    void clearArray(std::vector<node> &arr, std::vector<edge> &arr_edges)
    {
        arr.clear();
        arr_edges.clear();
    }

    void KrusDEMO(std::vector<node> &arr, std::vector<edge> &arr_edges)
    {

        const int n = 5;
        arr.resize(n);

        for (int i = 0; i < n; i++)
        {
            MakeSet(arr, i);
        }

        addEdge(arr_edges, 0, 1, 4);
        addEdge(arr_edges, 0, 2, 8);
        addEdge(arr_edges, 1, 2, 2);
        addEdge(arr_edges, 1, 3, 6);
        addEdge(arr_edges, 2, 3, 3);
        addEdge(arr_edges, 2, 4, 9);
        addEdge(arr_edges, 3, 4, 5);
        addEdge(arr_edges, 0, 4, 7);
        addEdge(arr_edges, 1, 4, 10);

        PrintEdges(arr_edges);

        std::vector<edge> path = Krusckall(arr, arr_edges);

        PrintEdges(path);
    }

    // DEMO_2

    void UnionDemo(std::vector<node> &arr)
    {
        int n = 10;
        arr.resize(n);

        // 1. MAKE_SET pentru 10 multimi + afisare
        for (int i = 0; i < n; i++)
        {
            MakeSet(arr, i);
        }
        printf("After MakeSet (10 sets):\n");
        PrintGroups(arr);

        Union(arr, 0, 1); 
        Union(arr, 2, 3);
        Union(arr, 1, 3); 
        Union(arr, 4, 5); 
        Union(arr, 5, 6); 

        printf("\nAfter 5 Unions (before FindSet):\n");
        PrintGroups(arr);
        PrintNodes(arr);

        printf("\nFindSet on 5 elements:\n");
        int elems[5] = {0, 2, 4, 6, 8};
        for (int i = 0; i < 5; i++)
        {
            printf("FindSet(%d) = %d\n", elems[i], FindSet(arr, elems[i]));
        }

        printf("\nAfter FindSet:\n");
        PrintGroups(arr);
        PrintNodes(arr); 
    }

public:
    // Generation phase

    void GenerateGraph(int n)
    {

        this->NodeArr.resize(n);
        this->Edges.clear();

        // used edge [i,j]
        std::vector<std::vector<bool>> usedEdges(n, std::vector<bool>(n, false));

        // random spanning tree
        for (int i = 1; i < n; i++)
        {

            int val = rand() % 10000;

            int j = rand() % i;
            usedEdges[i][j] = true;
            usedEdges[j][i] = true;
            addEdge(this->Edges, i, j, val);
        }
        int EdgeSize = this->Edges.size();
        while (EdgeSize < 4 * n)
        {
            int x = rand() % n;
            int y = rand() % n;
            if (x != y && usedEdges[x][y] == false)
            {
                int rand_val = rand() % 10000;
                usedEdges[x][y] = true;
                usedEdges[y][x] = true;
                addEdge(this->Edges, x, y, rand_val);
            }
            EdgeSize = this->Edges.size();
        }
    }

    Kruskall(int n)
    {
        this->NodeArr.resize(n);
        this->Edges.reserve(4 * n);
    }

    std::vector<edge> MST(Operation *Ops_MakeSet = nullptr, Operation *Ops_FindSet = nullptr, Operation *Ops_Union = nullptr)
    {
        return Krusckall(this->NodeArr, this->Edges, Ops_MakeSet, Ops_FindSet, Ops_Union);
    }

    void KruskallDemo()
    {
        KrusDEMO(this->NodeArr, this->Edges);
        clearArray(this->NodeArr, this->Edges);
    }

    void UnionFindDemo()
    {
        UnionDemo(this->NodeArr);
        clearArray(this->NodeArr, this->Edges);
    }

    ~Kruskall()
    {
        clearArray(this->NodeArr, this->Edges);
    }
};

void RunCasses(Kruskall *grap)
{

    for (int n = 100; n <= 10000; n += 100)
    {

        Operation ops_makeset = prf.createOperation("MakeSet", n);
        Operation ops_find = prf.createOperation("FindSet", n);
        Operation ops_union = prf.createOperation("Union", n);

        for (int test = 0; test < 5; test++)
        {
            grap->GenerateGraph(n);
            grap->MST(&ops_makeset, &ops_find, &ops_union);
        }
    }
    prf.divideValues("MakeSet", 5);
    prf.divideValues("FindSet", 5);
    prf.divideValues("Union", 5);

    prf.createGroup("MST", "MakeSet", "FindSet", "Union");
}

int main()
{

    auto a = Kruskall(12);
    srand(312454);
    if (DemoState)
    {

        printf("Demo 1 \n");
        a.KruskallDemo();

        printf("Demo 2 \n");
        a.UnionFindDemo();
    }
    else
    {
        RunCasses(&a);
        prf.showReport();
    }
}
