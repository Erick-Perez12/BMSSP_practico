#include <iostream>
#include <vector>
#include <queue>
#include <chrono>
#include <iomanip>
#include <random>
#include "graph.h"
#include "dijkstra.h"
#include "bmssp.h"

Graph generateRandomGraph(int n, int m, int seed = 42) {
    Graph g(n, 0);
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> distV(0, n-1);
    std::uniform_int_distribution<int> distW(1, 20);

    for (int i = 1; i < n; i++) {
        int u = distV(rng) % i;
        int w = distW(rng);
        g.addEdge(u, i, w);
    }

    for (int i = n-1; i < m; i++) {
        int u = distV(rng);
        int v = distV(rng);
        if (u == v) continue;
        int w = distW(rng);
        g.addEdge(u, v, w);
    }

    return g;
}

struct Result {
    int vertices;
    double time_dijkstra;
    double time_bmssp;
};

Result runTest(int vertices, int edges) {
    Graph g = generateRandomGraph(vertices, edges);

    int source = 0;
    int target = vertices - 1;

    std::vector<int> path;
    auto start = std::chrono::high_resolution_clock::now();
    int shortest_dijkstra = dijkstra(source, target, g, path);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed_dijkstra = end - start;

    start = std::chrono::high_resolution_clock::now();
    std::vector<long long> dist_bmssp = bmssp(g, source);
    end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed_bmssp = end - start;
    int shortest_bmssp = (dist_bmssp[target] >= 1e15 ? -1 : dist_bmssp[target]);

    std::cout << "Vertices: " << vertices << "\n";
    std::cout << "Dijkstra longitud camino: " << shortest_dijkstra << "\n";
    std::cout << "Camino: ";
    if (!path.empty()) {
        for (size_t i = 0; i < path.size(); i++) {
            std::cout << path[i];
            if (i < path.size() - 1) std::cout << " -> ";
        }
    }
    std::cout << "\nTiempo de ejecucion: " << elapsed_dijkstra.count() << " ms\n\n";
    std::cout << "BMSSP longitud camino: " << shortest_bmssp << "\n";
    std::cout << "Tiempo de ejecucion: " << elapsed_bmssp.count() << " ms\n";
    std::cout << "--------------------------------------------\n";
    return {vertices, elapsed_dijkstra.count(), elapsed_bmssp.count()};
}

int main() {
    std::vector<Result> results;
    results.push_back(runTest(10, 20));
    results.push_back(runTest(100, 500));
    results.push_back(runTest(1000, 5000));
    results.push_back(runTest(10000, 20000));
    results.push_back(runTest(100000, 200000));
    results.push_back(runTest(5000000, 25000000));

    std::cout << "\nTabla comparativa:\n";
    std::cout << "Grafo | Dijkstra(ms) | BMSSP(ms) | SpeedUp\n";
    std::cout << "--------------------------------------------\n";
    for (auto &r : results) {
        double speedup = r.time_dijkstra / r.time_bmssp;
        std::cout << std::setw(5) << r.vertices << " | "
                  << std::setw(12) << r.time_dijkstra << " | "
                  << std::setw(9) << r.time_bmssp << " | "
                  << std::fixed << std::setprecision(2) << speedup << "x\n";
    }
    return 0;
}
