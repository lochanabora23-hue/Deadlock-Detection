/*
 * Project: Deadlock Detection System using Resource Allocation Graph (RAG)
 * Algorithm: Depth First Search (DFS) cycle detection
 *
 * Assumption:
 * Each resource type has exactly ONE instance.
 * Therefore, a directed cycle in the RAG indicates deadlock.
 *
 * Input:
 * 1. Number of processes (1 to 20)
 * 2. Number of resource types (1 to 20)
 * 3. Allocation matrix (0 or 1)
 * 4. Request matrix (0 or 1)
 *
 * Compile: gcc deadlock_detection.c -o deadlock_detection
 * Run:     ./deadlock_detection
 */

#include <stdio.h>

#define MAX 20
#define MAX_NODES (2 * MAX)

int adj[MAX_NODES][MAX_NODES];
int color[MAX_NODES];       /* 0 = unvisited, 1 = in current DFS path, 2 = finished */
int stack[MAX_NODES];
int top = -1;
int n, m;
int cycle_found = 0;

void printNode(int node)
{
    if (node < n)
        printf("P%d", node + 1);
    else
        printf("R%d", node - n + 1);
}

/* DFS detects a back edge to a node currently in the recursion path. */
void dfs(int u)
{
    int v;

    color[u] = 1;
    stack[++top] = u;

    for (v = 0; v < n + m && !cycle_found; v++)
    {
        if (adj[u][v])
        {
            if (color[v] == 0)
            {
                dfs(v);
            }
            else if (color[v] == 1)
            {
                int i = top;

                while (i >= 0 && stack[i] != v)
                    i--;

                if (i >= 0)
                {
                    int j;
                    printf("\nDeadlock cycle: ");

                    for (j = i; j <= top; j++)
                    {
                        printNode(stack[j]);
                        printf(" -> ");
                    }

                    printNode(v);
                    printf("\n");
                    cycle_found = 1;
                }
            }
        }
    }

    top--;
    color[u] = 2;
}

int main(void)
{
    int allocation[MAX][MAX];
    int request[MAX][MAX];
    int i, j;

    printf("DEADLOCK DETECTION USING RESOURCE ALLOCATION GRAPH\n");
    printf("--------------------------------------------------\n");

    printf("Enter number of processes (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
    {
        printf("Invalid number of processes.\n");
        return 1;
    }

    printf("Enter number of resource types (1-%d): ", MAX);
    if (scanf("%d", &m) != 1 || m < 1 || m > MAX)
    {
        printf("Invalid number of resource types.\n");
        return 1;
    }

    printf("\nEnter allocation matrix (%d x %d; use only 0 or 1):\n", n, m);
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            if (scanf("%d", &allocation[i][j]) != 1 ||
                (allocation[i][j] != 0 && allocation[i][j] != 1))
            {
                printf("Invalid allocation matrix value. Enter 0 or 1.\n");
                return 1;
            }
        }
    }

    printf("\nEnter request matrix (%d x %d; use only 0 or 1):\n", n, m);
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            if (scanf("%d", &request[i][j]) != 1 ||
                (request[i][j] != 0 && request[i][j] != 1))
            {
                printf("Invalid request matrix value. Enter 0 or 1.\n");
                return 1;
            }
        }
    }

    /* Allocation edge: Resource Rj -> Process Pi */
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            if (allocation[i][j] == 1)
                adj[n + j][i] = 1;
        }
    }

    /* Request edge: Process Pi -> Resource Rj */
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            if (request[i][j] == 1)
                adj[i][n + j] = 1;
        }
    }

    /* Run DFS from every unvisited node, including disconnected components. */
    for (i = 0; i < n + m && !cycle_found; i++)
    {
        if (color[i] == 0)
            dfs(i);
    }

    printf("\nResult: ");
    if (cycle_found)
        printf("DEADLOCK EXISTS.\n");
    else
        printf("NO DEADLOCK EXISTS.\n");

    printf("\nNote: This cycle-based test is valid when each resource type has\n");
    printf("exactly one instance.\n");

    return 0;
}
