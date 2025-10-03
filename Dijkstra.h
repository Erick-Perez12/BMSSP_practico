#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <queue>
#include <vector>
#include "graph.h"
#define oo 0x3f3f3f3f 

struct State {
    int node;
    int cost; 
    State(int _node, int _cost) : node(_node), cost(_cost) {} 
    bool operator <(const State &b) const 
    {
        return cost > b.cost;
    }
};
int dijkstra(int begin, int end, const Graph& graph, std::vector<int>& path);

#endif 