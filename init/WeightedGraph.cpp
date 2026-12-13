#include "WeightedGraph.h"
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>

using namespace std;

WeightedGraph::WeightedGraph() {}
int WeightedGraph::addVertex() {
    adjacency.emplace_back();
    return static_cast<int>(adjacency.size()) - 1; // TODO Q2
}
bool WeightedGraph::addEdge(int from, int to, int minutes, int routeId) {
    if (!isValidVertex(from) || !isValidVertex(to) || from == to) return false;
    if (minutes <= 0 || routeId < 0) return false;
    vector<Edge>& edges = adjacency[from];
    for (Edge& edge : edges) {
        if (edge.to == to && edge.routeId == routeId) {
            edge.minutes = minutes;
            return true;
        }
    }
    edges.emplace_back(to, minutes, routeId);
    return true; // TODO Q2
}
std::vector<Edge> WeightedGraph::neighbors(int from) const {
    if (!isValidVertex(from)) return {};
    return adjacency[from]; // TODO Q2
}
PathResult WeightedGraph::bfs(int source, int target) const {
    if (!isValidVertex(source) || !isValidVertex(target)) return PathResult();
    const size_t n = adjacency.size();
    vector<int> parent(n, -1);
    vector<int> parentMinutes(n, 0);
    vector<bool> visited(n, false);
    queue<int> frontier;
    visited[source] = true;
    frontier.push(source);
    while (!frontier.empty() && !visited[target]) {
        const int current = frontier.front();
        frontier.pop();
        for (const Edge& edge : adjacency[current]) {
            if (visited[edge.to]) continue;
            visited[edge.to] = true;
            parent[edge.to] = current;
            parentMinutes[edge.to] = edge.minutes;
            if (edge.to == target) break;
            frontier.push(edge.to);
        }
    }
    if (!visited[target]) return PathResult();
    PathResult result;
    result.vertices = tracePath(source, target, parent);
    result.totalMinutes = 0;
    for (int vertex = target; vertex != source; vertex = parent[vertex])
        result.totalMinutes += parentMinutes[vertex];
    return result; // TODO Q3
}
PathResult WeightedGraph::dijkstra(int source, int target) const {
    if (!isValidVertex(source) || !isValidVertex(target)) return PathResult();
    vector<long long> dist;
    vector<int> parent;
    runDijkstra(source, target, dist, parent);
    if (dist[target] < 0) return PathResult();
    PathResult result;
    result.vertices = tracePath(source, target, parent);
    result.totalMinutes = dist[target];
    return result; // TODO Q4
}
vector<long long> WeightedGraph::shortestTimesFrom(int source) const {
    if (!isValidVertex(source)) return vector<long long>(adjacency.size(), -1);
    vector<long long> dist;
    vector<int> parent;
    runDijkstra(source, -1, dist, parent);
    return dist; // TODO Q4
}
bool WeightedGraph::isValidVertex(int vertex) const {
    return vertex >= 0 && static_cast<size_t>(vertex) < adjacency.size();
}
void WeightedGraph::runDijkstra(int source, int target, vector<long long>& dist, vector<int>& parent) const {
    typedef pair<long long, int> Entry;
    dist.assign(adjacency.size(), -1);
    parent.assign(adjacency.size(), -1);
    priority_queue<Entry, vector<Entry>, greater<Entry>> pending;
    dist[source] = 0;
    pending.push(Entry(0, source));
    while (!pending.empty()) {
        const long long time = pending.top().first;
        const int current = pending.top().second;
        pending.pop();
        if (time != dist[current]) continue;
        if (current == target) return;
        for (const Edge& edge : adjacency[current]) {
            const long long candidate = time + edge.minutes;
            if (dist[edge.to] < 0 || candidate < dist[edge.to]) {
                dist[edge.to] = candidate;
                parent[edge.to] = current;
                pending.push(Entry(candidate, edge.to));
            }
        }
    }
}
std::vector<int> WeightedGraph::tracePath(int source, int target, const vector<int>& parent) {
    vector<int> path;
    for (int vertex = target; vertex != source; vertex = parent[vertex])
        path.push_back(vertex);
    path.push_back(source);
    reverse(path.begin(), path.end());
    return path;
}