#include <stdio.h>
#include <conio.h>
#include <graphics.h>
#include <string.h>

#define MAX 10
#define INF 9999

int cost[MAX][MAX], dist[MAX], visited[MAX], parent[MAX];
char places[MAX][20];
int n;

// Node positions for drawing (fixed layout)
int x[MAX] = {100, 250, 400, 150, 350};
int y[MAX] = {100, 80, 100, 250, 250};

// Function to print path (console)
void printPath(int node)
{
    if (parent[node] == -1)
        return;

    printPath(parent[node]);
    printf(" -> %s", places[node]);
}

// Draw graph
void drawGraph()
{
    int i, j;

    // Draw edges
    setcolor(WHITE);
    for(i = 0; i < n; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(cost[i][j] != INF)
            {
                line(x[i], y[i], x[j], y[j]);
            }
        }
    }

    // Draw nodes
    for(i = 0; i < n; i++)
    {
        setcolor(YELLOW);
        circle(x[i], y[i], 20);
        outtextxy(x[i]-10, y[i]-5, places[i]);
    }
}

// Highlight shortest path
void drawPath(int end)
{
    int current = end;

    setcolor(RED);
    setlinestyle(SOLID_LINE, 0, 3);

    while(parent[current] != -1)
    {
        int p = parent[current];
        line(x[p], y[p], x[current], y[current]);
        current = p;
    }
}

// Dijkstra Algorithm
void dijkstra(int start)
{
    int i, j, min, next;

    for(i = 0; i < n; i++)
    {
        dist[i] = cost[start][i];
        parent[i] = start;
        visited[i] = 0;
    }

    dist[start] = 0;
    visited[start] = 1;
    parent[start] = -1;

    for(i = 1; i < n; i++)
    {
        min = INF;

        for(j = 0; j < n; j++)
        {
            if(!visited[j] && dist[j] < min)
            {
                min = dist[j];
                next = j;
            }
        }

        visited[next] = 1;

        for(j = 0; j < n; j++)
        {
            if(!visited[j] && (min + cost[next][j] < dist[j]))
            {
                dist[j] = min + cost[next][j];
                parent[j] = next;
            }
        }
    }
}

void main()
{
    int i, j, start, end;
    int gd = DETECT, gm;

    clrscr();

    printf("==== GPS Navigation System ====\n");

    printf("\nEnter number of locations (max 5 recommended): ");
    scanf("%d", &n);

    // Input location names
    printf("\nEnter location names:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%s", places[i]);
    }

    // Input cost matrix
    printf("\nEnter distance matrix:\n");
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);

            if(cost[i][j] == 0 && i != j)
                cost[i][j] = INF;
        }
    }

    printf("\nLocations:\n");
    for(i = 0; i < n; i++)
    {
        printf("%d -> %s\n", i, places[i]);
    }

    printf("\nEnter source index: ");
    scanf("%d", &start);

    printf("Enter destination index: ");
    scanf("%d", &end);

    dijkstra(start);

    // Console Output
    printf("\n===== SHORTEST PATH =====\n");
    printf("From %s to %s:\n", places[start], places[end]);

    printf("Path: %s", places[start]);
    printPath(end);

    printf("\nTotal Distance: %d\n", dist[end]);

    printf("\nPress any key to see graphical output...");
    getch();

    // Initialize graphics
    initgraph(&gd, &gm, "C:\\TURBOC3\\BGI");

    // Draw graph
    drawGraph();

    // Highlight shortest path
    drawPath(end);

    // Title
    outtextxy(150, 20, "GPS Navigation - Shortest Path");

    getch();
    closegraph();
}