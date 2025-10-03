#ifndef GRAPH_H
#define GRAPH_H
#include <vector>

struct Edge {
    int node;
    int cost;
    Edge(int _node, int _cost) : node(_node), cost(_cost) {}
    Edge() : node(-1), cost(-1) {}
};

struct Graph {
    std::vector<std::vector<Edge>> G; 
    int V;
    int E;

    Graph(int _V = 0, int _E = 0) : V(_V), E(_E) {
        G.resize(V);
    }
    void addEdge(int origen, int destino, int peso) {
        G[origen].push_back(Edge(destino, peso));
        G[destino].push_back(Edge(origen, peso)); 
        E++;
    }
};

#endif 
