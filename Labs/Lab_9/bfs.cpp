#include <stdlib.h>
#include <queue>
#include <string.h>
#include "bfs.h"

#define NOTNEIGHBOUR -1

bool isBounded(int x, int y, const Grid *grid)
{

    if (x < 0 || x >= grid->cols)
    {
        return false;
    }

    if (y < 0 || y >= grid->rows)
    {
        return false;
    }

    return true;
}

int get_neighbors(const Grid *grid, Point p, Point neighb[])
{
    // UP : x= const, y = -1
    // DOWN : x= const, y = +1
    // left x = -1 , y const
    // right x = 1 , y const
    const int dy[] = {-1, 1, 0, 0};
    const int dx[] = {0, 0, -1, 1};

    int k = 0;

    for (int i = 0; i < 4; i++)
    {
        int newX = dx[i] + p.col;
        int newY = dy[i] + p.row;
        if (isBounded(newX, newY, grid) && grid->mat[newY][newX] == 0)
        {
            // printf("%d Grid size \n", grid->cols);
            // printf("Neighbour value is %d at position (%d,%d)\n", grid->mat[newY][newX], newY, newX);
            neighb[k] = {newY, newX};
            k++;
        }
    }
    // TODO: fill the array neighb with the neighbors of the point p and return the number of neighbors
    // the point p will have at most 4 neighbors (up, down, left, right)
    // avoid the neighbors that are outside the grid limits or fall into a wall
    // note: the size of the array neighb is guaranteed to be at least 4
    return k;
}

void grid_to_graph(const Grid *grid, Graph *graph)
{
    // we need to keep the nodes in a matrix, so we can easily refer to a position in the grid
    Node *nodes[MAX_ROWS][MAX_COLS];
    int i, j, k;
    Point neighb[4];

    // compute how many nodes we have and allocate each node
    graph->nrNodes = 0;
    for (i = 0; i < grid->rows; ++i)
    {
        for (j = 0; j < grid->cols; ++j)
        {
            if (grid->mat[i][j] == 0)
            {
                nodes[i][j] = (Node *)malloc(sizeof(Node));
                memset(nodes[i][j], 0, sizeof(Node)); // initialize all fields with 0/NULL
                nodes[i][j]->position.row = i;
                nodes[i][j]->position.col = j;
                ++graph->nrNodes;
            }
            else
            {
                nodes[i][j] = NULL;
            }
        }
    }
    graph->v = (Node **)malloc(graph->nrNodes * sizeof(Node *));
    k = 0;
    for (i = 0; i < grid->rows; ++i)
    {
        for (j = 0; j < grid->cols; ++j)
        {
            if (nodes[i][j] != NULL)
            {
                graph->v[k++] = nodes[i][j];
            }
        }
    }

    // compute the adjacency list for each node
    for (i = 0; i < graph->nrNodes; ++i)
    {
        graph->v[i]->adjSize = get_neighbors(grid, graph->v[i]->position, neighb);
        if (graph->v[i]->adjSize != 0)
        {
            graph->v[i]->adj = (Node **)malloc(graph->v[i]->adjSize * sizeof(Node *));
            k = 0;
            for (j = 0; j < graph->v[i]->adjSize; ++j)
            {
                if (neighb[j].row >= 0 && neighb[j].row < grid->rows &&
                    neighb[j].col >= 0 && neighb[j].col < grid->cols &&
                    grid->mat[neighb[j].row][neighb[j].col] == 0)
                {
                    if (neighb[j].col != NOTNEIGHBOUR && neighb[j].row != NOTNEIGHBOUR)
                    {
                        graph->v[i]->adj[k++] = nodes[neighb[j].row][neighb[j].col];
                    }
                }
            }
            if (k < graph->v[i]->adjSize)
            {
                // get_neighbors returned some invalid neighbors
                graph->v[i]->adjSize = k;
                graph->v[i]->adj = (Node **)realloc(graph->v[i]->adj, k * sizeof(Node *));
            }
        }
    }
}

void free_graph(Graph *graph)
{
    if (graph->v != NULL)
    {
        for (int i = 0; i < graph->nrNodes; ++i)
        {
            if (graph->v[i] != NULL)
            {
                if (graph->v[i]->adj != NULL)
                {
                    free(graph->v[i]->adj);
                    graph->v[i]->adj = NULL;
                }
                graph->v[i]->adjSize = 0;
                free(graph->v[i]);
                graph->v[i] = NULL;
            }
        }
        free(graph->v);
        graph->v = NULL;
    }
    graph->nrNodes = 0;
}

Node *dequeNode(std::queue<Node *> *q, Operation *op = nullptr)
{
    // nu verific ca gen acel while nu permite sa se intample asta e gen daca dai dequque random in cod
    if (q->empty())
    {
        printf("Coada goala \n");
        return nullptr;
    }

    if (op != nullptr)
    {
        op->count(2);
    }

    Node *auxNode = q->front();
    q->pop();
    return auxNode;
}

int checkWhilecond(Operation *op)
{
    if (op != nullptr)
    {
        op->count();
    }
    return 1;
}

void bfs(Graph *graph, Node *s, Operation *op)
{

    // TOOD: implement the BFS algorithm on the graph, starting from the node s
    // at the end of the algorithm, every node reachable from s should have the color BLACK
    // for all the visited nodes, the minimum distance from s (dist) and the parent in the BFS tree should be set
    // for counting the number of operations, the optional op parameter is received
    // since op can be NULL (when we are calling the bfs for display purposes), you should check it before counting:
    // if(op != NULL) op->count();

    for (int i = 0; i < graph->nrNodes; i++)
    {

        if (op != nullptr)
        {
            op->count(3);
        }

        graph->v[i]->parent = nullptr;
        graph->v[i]->color = COLOR_WHITE;
        graph->v[i]->dist = -1;
    }

    std::queue<Node *> q;

    if (op != nullptr)
    {
        op->count(3);
    }
    q.push(s);
    s->color = COLOR_GRAY;
    s->dist = 0;

    while (checkWhilecond(op) && !q.empty())
    {
        Node *u = dequeNode(&q, op);
        for (int i = 0; i < u->adjSize; i++)
        {
            if (op != nullptr)
            {
                op->count();
            }
            Node *neigh = u->adj[i]; // i consider this an operation since what if it alocates far an its gonna take a bit of time not similar to index or whatever

            if (op != nullptr)
            {
                op->count();
            }

            if (neigh->color == COLOR_WHITE)
            {

                if (op != nullptr)
                {
                    op->count(4);
                }
                q.push(neigh);
                neigh->color = COLOR_GRAY;
                neigh->parent = u;
                neigh->dist = u->dist + 1;
            }
        }
        if (op != nullptr)
        {
            op->count();
        }
        u->color = COLOR_BLACK;
    }
}

const int SPACE_LENGHT = 4;

void PrettyPrint(int node, int n, int *p, Point *repr, int level = 0)
{
    for (int i = 0; i < level; i++)
    {
        for (int j = 0; j < SPACE_LENGHT; j++)
        {
            printf(" ");
        }
    }

    printf("(%d),(%d) \n", repr[node].row, repr[node].col);

    for (int i = 0; i < n; i++)
    {
        if (p[i] == node)
        {
            PrettyPrint(i, n, p, repr, level + 1);
        }
    }
}

void PrettyPrintWrapper(int *p, int n, Point *repr)
{
    int root = -1;
    for (int i = 0; i < n; i++)
    {
        if (p[i] == -1)
        {
            root = i;
            break;
        }
    }

    if (root != -1)
    {
        PrettyPrint(root, n, p, repr);
    }
}

void print_bfs_tree(Graph *graph)
{
    // first, we will represent the BFS tree as a parent array
    int n = 0;          // the number of nodes
    int *p = NULL;      // the parent array
    Point *repr = NULL; // the representation for each element in p

    // some of the nodes in graph->v may not have been reached by BFS
    // p and repr will contain only the reachable nodes
    int *transf = (int *)malloc(graph->nrNodes * sizeof(int));
    for (int i = 0; i < graph->nrNodes; ++i)
    {
        if (graph->v[i]->color == COLOR_BLACK)
        {
            transf[i] = n;
            ++n;
        }
        else
        {
            transf[i] = -1;
        }
    }
    if (n == 0)
    {
        // no BFS tree
        free(transf);
        return;
    }

    int err = 0;
    p = (int *)malloc(n * sizeof(int));
    repr = (Point *)malloc(n * sizeof(Node));
    for (int i = 0; i < graph->nrNodes && !err; ++i)
    {
        if (graph->v[i]->color == COLOR_BLACK)
        {
            if (transf[i] < 0 || transf[i] >= n)
            {
                err = 1;
            }
            else
            {
                repr[transf[i]] = graph->v[i]->position;
                if (graph->v[i]->parent == NULL)
                {
                    p[transf[i]] = -1;
                }
                else
                {
                    err = 1;
                    for (int j = 0; j < graph->nrNodes; ++j)
                    {
                        if (graph->v[i]->parent == graph->v[j])
                        {
                            if (transf[j] >= 0 && transf[j] < n)
                            {
                                p[transf[i]] = transf[j];
                                err = 0;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    free(transf);
    transf = NULL;

    if (!err)
    {
        // TODO: pretty print the BFS tree
        // the parrent array is p (p[k] is the parent for node k or -1 if k is the root)
        // when printing the node k, print repr[k] (it contains the row and column for that point)
        // you can adapt the code for transforming and printing multi-way trees from the previous labs
        PrettyPrintWrapper(p, n, repr);
    }

    if (p != NULL)
    {
        free(p);
        p = NULL;
    }
    if (repr != NULL)
    {
        free(repr);
        repr = NULL;
    }
}

int shortest_path(Graph *graph, Node *start, Node *end, Node *path[])
{
    // TODO: compute the shortest path between the nodes start and end in the given graph
    // the nodes from the path, should be filled, in order, in the array path
    // the number of nodes filled in the path array should be returned
    // if end is not reachable from start, return -1
    // note: the size of the array path is guaranteed to be at least 1000

    if (start == nullptr || end == nullptr)
    {
        return -1;
    }

    // BFS does reinitilization inside

    bfs(graph, start);
    if (end->color != COLOR_BLACK)
    {
        return -1;
    }

    Node *pathAux[1000];
    int lenght = 0;

    pathAux[lenght] = end;
    lenght++;
    while (pathAux[lenght - 1] != start)
    {
        pathAux[lenght] = pathAux[lenght - 1]->parent;
        lenght++;
    }

    // go reverse order now

    for (int i = 0; i < lenght; i++)
    {
        path[i] = pathAux[lenght - i - 1];
    }
    return lenght;
}

void ConncetedGraphGeneratin(Graph *graf, int nrEdges)
{

    int Vertix = graf->nrNodes;
    bool arrayEdgeFreq[Vertix][Vertix];
    for (int i = 0; i < Vertix; i++)
    {
        for (int j = 0; j < Vertix; j++)
            arrayEdgeFreq[i][j] = false;
    }

    int edgeAdded = 0;
    for (int i = 1; i < Vertix; i++)
    {
        int rands = rand() % i;
        arrayEdgeFreq[i][rands] = true;
        arrayEdgeFreq[rands][i] = true;
        edgeAdded++;
    }

    while (edgeAdded < nrEdges)
    {
        int u = rand() % Vertix;
        int v = rand() % Vertix;

        if (u != v && !arrayEdgeFreq[u][v])
        {
            arrayEdgeFreq[u][v] = true;
            arrayEdgeFreq[v][u] = true;
            edgeAdded++;
        }
    }

    for (int i = 0; i < Vertix; i++)
    {
        int sizeAdj = 0;
        for (int j = 0; j < Vertix; j++)
        {
            if (arrayEdgeFreq[i][j])
            {
                sizeAdj++; // if there is an edge we will eventually add it to
            }
        }

        graf->v[i]->adjSize = sizeAdj;
        if (sizeAdj > 0)
        {
            graf->v[i]->adj = (Node **)malloc(sizeAdj * sizeof(Node *));
            int poz = 0;
            for (int j = 0; j < Vertix; j++)
            {
                if (arrayEdgeFreq[i][j])
                {
                    graf->v[i]->adj[poz] = graf->v[j];
                    poz++;
                }
            }
        }
        else
        {
            graf->v[i]->adj = nullptr;
        }
    }
}

void performance()
{
    int n, i;
    Profiler p("bfs");

    // vary the number of edges
    for (n = 1000; n <= 4500; n += 100)
    {
        Operation op = p.createOperation("bfs-edges", n);
        Graph graph;
        graph.nrNodes = 100;
        // initialize the nodes of the graph
        graph.v = (Node **)malloc(graph.nrNodes * sizeof(Node *));
        for (i = 0; i < graph.nrNodes; ++i)
        {
            graph.v[i] = (Node *)malloc(sizeof(Node));
            memset(graph.v[i], 0, sizeof(Node));
        }
        // TODO: generate n random edges
        // make sure the generated graph is connected

        ConncetedGraphGeneratin(&graph, n);

        bfs(&graph, graph.v[0], &op);
        free_graph(&graph);
    }

    // vary the number of vertices
    for (n = 100; n <= 200; n += 10)
    {
        Operation op = p.createOperation("bfs-vertices", n);
        Graph graph;
        graph.nrNodes = n;
        // initialize the nodes of the graph
        graph.v = (Node **)malloc(graph.nrNodes * sizeof(Node *));
        for (i = 0; i < graph.nrNodes; ++i)
        {
            graph.v[i] = (Node *)malloc(sizeof(Node));
            memset(graph.v[i], 0, sizeof(Node));
        }
        // TODO: generate 4500 random edges
        // make sure the generated graph is connected
        ConncetedGraphGeneratin(&graph, 4500);
        bfs(&graph, graph.v[0], &op);
        free_graph(&graph);
    }

    p.showReport();
}
