// mst_gui_fixed.cpp
// MINI PROJECT DAA LAB - railway network (Kruskal MST visualizer)
// Note: requires a BGI-compatible graphics library (WinBGI or equivalent) for <graphics.h>

#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
#include <cstdio>

struct Edge { int src, dest, weight; };
struct Graph { int V, E; std::vector<Edge> edges; };
struct Subset { int parent, rank; };

int findSet(std::vector<Subset>& subsets, int i) {
    if (subsets[i].parent != i)
        subsets[i].parent = findSet(subsets, subsets[i].parent);
    return subsets[i].parent;
}

void Union(std::vector<Subset>& subsets, int x, int y) {
    int xroot = findSet(subsets, x);
    int yroot = findSet(subsets, y);
    if (xroot == yroot) return;
    if (subsets[xroot].rank < subsets[yroot].rank)
        subsets[xroot].parent = yroot;
    else if (subsets[xroot].rank > subsets[yroot].rank)
        subsets[yroot].parent = xroot;
    else {
        subsets[yroot].parent = xroot;
        subsets[xroot].rank++;
    }
}

std::vector<Edge> KruskalMST(Graph& graph) {
    std::vector<Edge> result;
    std::sort(graph.edges.begin(), graph.edges.end(),
              [](const Edge& a, const Edge& b){ return a.weight < b.weight; });

    std::vector<Subset> subsets(graph.V);
    for (int v = 0; v < graph.V; v++) { subsets[v].parent = v; subsets[v].rank = 0; }

    for (const auto& e : graph.edges) {
        int x = findSet(subsets, e.src);
        int y = findSet(subsets, e.dest);
        if (x != y) {
            result.push_back(e);
            Union(subsets, x, y);
        }
        if ((int)result.size() == graph.V - 1) break;
    }
    return result;
}

void drawEdgeWeight(int x1, int y1, int x2, int y2, int weight) {
    int mx = (x1 + x2) / 2;
    int my = (y1 + y2) / 2;
    char buf[32];
    sprintf(buf, "%d", weight);
    // Draw a small background ellipse for readability
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(mx, my - 10, 18, 12);
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(mx - 6, my - 16, buf);
}

int main() {
    Graph graph;
    std::cout << "Enter number of stations (vertices): ";
    std::cin >> graph.V;
    std::cout << "Enter number of tracks (edges): ";
    std::cin >> graph.E;

    if (!std::cin || graph.V <= 0 || graph.E < 0) {
        std::cerr << "Invalid input. Vertices must be > 0 and edges >= 0.\n";
        return 1;
    }

    if (graph.V > 30) {
        std::cout << "Warning: large vertex count may overlap nodes in the visualizer.\n";
    }

    graph.edges.resize(graph.E);
    std::cout << "Enter edges as: src dest weight  (vertices assumed 0 .. " << graph.V - 1 << ")\n";
    for (int i = 0; i < graph.E; i++) {
        std::cin >> graph.edges[i].src >> graph.edges[i].dest >> graph.edges[i].weight;
        if (graph.edges[i].src < 0 || graph.edges[i].src >= graph.V ||
            graph.edges[i].dest < 0 || graph.edges[i].dest >= graph.V) {
            std::cerr << "Warning: edge " << i << " has vertex outside range 0.." << graph.V - 1 << "\n";
        }
    }

    std::vector<Edge> mstEdges = KruskalMST(graph);

    int totalCost = 0;
    std::cout << "\nMST Edges (src -- dest : weight)\n";
    for (const auto& e : mstEdges) {
        std::cout << e.src << " -- " << e.dest << " : " << e.weight << "\n";
        totalCost += e.weight;
    }
    std::cout << "Total MST Cost = " << totalCost << "\n";

    // --- Graphics window ---
    int width = 900, height = 650;
    initwindow(width, height, "Kruskal MST Visualizer");

    const double PI = acos(-1.0);
    int cx = width / 2, cy = height / 2;
    int r = std::min(width, height) / 3;
    std::vector<std::pair<int,int>> positions(graph.V);
    for (int i = 0; i < graph.V; i++) {
        double ang = 2.0 * PI * i / graph.V;
        int x = (int)std::round(cx + r * cos(ang));
        int y = (int)std::round(cy + r * sin(ang));
        positions[i] = { x, y };
    }

    // Draw all edges (light gray, thin)
    setcolor(LIGHTGRAY);
    setlinestyle(SOLID_LINE, 0, 1);
    for (const auto& e : graph.edges) {
        if (e.src >= 0 && e.src < graph.V && e.dest >= 0 && e.dest < graph.V)
            line(positions[e.src].first, positions[e.src].second,
                 positions[e.dest].first, positions[e.dest].second);
    }

    // Draw MST edges (red, thicker)
    setcolor(RED);
    setlinestyle(SOLID_LINE, 0, 3);
    for (const auto& e : mstEdges) {
        if (e.src >= 0 && e.src < graph.V && e.dest >= 0 && e.dest < graph.V) {
            line(positions[e.src].first, positions[e.src].second,
                 positions[e.dest].first, positions[e.dest].second);
            drawEdgeWeight(positions[e.src].first, positions[e.src].second,
                           positions[e.dest].first, positions[e.dest].second, e.weight);
        }
    }

    // Draw node labels (stations)
    for (int i = 0; i < graph.V; i++) {
        setcolor(BLUE);
        fillellipse(positions[i].first, positions[i].second, 12, 12);

        char buf[32];
        sprintf(buf, "%d", i);
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        outtextxy(positions[i].first - 6, positions[i].second - 26, buf);
    }

    // Draw weights for non-MST edges too (smaller)
    setlinestyle(DOTTED_LINE, 0, 1);
    for (const auto& e : graph.edges) {
        bool inMST = false;
        for (const auto& me : mstEdges)
            if ((me.src==e.src && me.dest==e.dest) || (me.src==e.dest && me.dest==e.src)) { inMST = true; break; }
        if (!inMST) {
            if (e.src >= 0 && e.src < graph.V && e.dest >= 0 && e.dest < graph.V) {
                drawEdgeWeight(positions[e.src].first, positions[e.src].second,
                               positions[e.dest].first, positions[e.dest].second, e.weight);
            }
        }
    }

    // Legend / info
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    char costTxt[64];
    sprintf(costTxt, "Total MST Cost = %d", totalCost);
    outtextxy(10, 10, costTxt);
    outtextxy(10, 40, "Red lines = MST edges, Gray = all edges");
    outtextxy(10, 70, "Press ESC to exit");

    // Wait until ESC
    while (true) {
        if (kbhit()) {
            int ch = getch();
            if (ch == 27) break; // ESC
        }
    }

    closegraph();
    return 0;
}
