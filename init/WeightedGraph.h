#ifndef DSA_WEIGHTED_GRAPH_H
#define DSA_WEIGHTED_GRAPH_H
#include "support/IGraph.h"

class WeightedGraph : public IGraph {
private:
    // TODO Q2-Q4: adjacency list and any private helpers.
public:
    WeightedGraph();
    int addVertex() override;
    bool addEdge(int from, int to, int minutes, int routeId) override;
    std::vector<Edge> neighbors(int from) const override;
    PathResult bfs(int source, int target) const override;
    PathResult dijkstra(int source, int target) const override;
    std::vector<long long> shortestTimesFrom(int source) const override;
};
#endif
