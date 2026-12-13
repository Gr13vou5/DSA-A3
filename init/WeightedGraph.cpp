#include "WeightedGraph.h"

WeightedGraph::WeightedGraph() {}
int WeightedGraph::addVertex() {
    return -1; // TODO Q2
}
bool WeightedGraph::addEdge(int from, int to, int minutes, int routeId) {
    (void)from; (void)to; (void)minutes; (void)routeId;
    return false; // TODO Q2
}
std::vector<Edge> WeightedGraph::neighbors(int from) const {
    (void)from;
    return {}; // TODO Q2
}
PathResult WeightedGraph::bfs(int source, int target) const {
    (void)source; (void)target;
    return PathResult(); // TODO Q3
}
PathResult WeightedGraph::dijkstra(int source, int target) const {
    (void)source; (void)target;
    return PathResult(); // TODO Q4
}
std::vector<long long> WeightedGraph::shortestTimesFrom(int source) const {
    (void)source;
    return {}; // TODO Q4
}
