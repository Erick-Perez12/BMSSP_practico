#include "dijkstra.h"
#include <algorithm> 

int dijkstra(int begin, int end, const Graph& graph, std::vector<int>& path) {
    std::priority_queue<State> pq;
    std::vector<int> Dist(graph.V, oo);
    std::vector<bool> mark(graph.V, false);
    std::vector<int> prev(graph.V, -1); 
    Dist[begin] = 0;
    pq.push(State(begin, 0));
    while (!pq.empty()) {
        State st = pq.top(); pq.pop();
        if (mark[st.node]) continue; 
        mark[st.node] = true;
        if (st.node == end) {
            path.clear();
            for (int v = end; v != -1; v = prev[v]) {
                path.push_back(v);
            }
            std::reverse(path.begin(), path.end());
            return st.cost;
        }

        for (const Edge& edge : graph.G[st.node]) {
            int next = edge.node;
            int newCost = Dist[st.node] + edge.cost;
            if (!mark[next] && newCost < Dist[next]) {
                Dist[next] = newCost;
                prev[next] = st.node; 
                pq.push(State(next, newCost));
            }
        }
    }
    path.clear(); 
    return -1;
}