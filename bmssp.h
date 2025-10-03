#ifndef BMSSP_H
#define BMSSP_H
#include "graph.h"
#include <vector>

using ll = long long;
static const ll BMSSP_INF = (1LL<<60);
std::vector<ll> bmssp(const Graph& graph, int source);

#endif 
