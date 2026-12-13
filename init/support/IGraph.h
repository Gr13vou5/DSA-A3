#ifndef DSA_I_GRAPH_H
#define DSA_I_GRAPH_H
#include <vector>

// Directed bus connection. Different route IDs may share (from, to).
struct Edge {
    int to;
    int minutes;
    int routeId;
    Edge(int destination = 0, int travelTime = 0, int route = 0)
        : to(destination), minutes(travelTime), routeId(route) {}
};

struct PathResult {
    std::vector<int> vertices;
    long long totalMinutes;
    PathResult() : totalMinutes(-1) {}
    bool reachable() const { return !vertices.empty(); }
};

class IGraph {
public:
    virtual ~IGraph() {}
    virtual int addVertex() = 0;
    virtual bool addEdge(int from, int to, int minutes, int routeId) = 0;
    virtual std::vector<Edge> neighbors(int from) const = 0;
    virtual PathResult bfs(int source, int target) const = 0;
    virtual PathResult dijkstra(int source, int target) const = 0;
    // One-to-all shortest travel times; -1 for each unreachable vertex.
    virtual std::vector<long long> shortestTimesFrom(int source) const = 0;
};
#endif
