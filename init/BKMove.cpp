#include "BKMove.h"
#include <algorithm>
#include <functional>
#include <map>
#include <queue>
#include <utility>

using namespace std;

BKMove::BKMove(std::size_t maxStops) : stopTable(maxStops) {} // TODO Q5
bool BKMove::addStop(const std::string& stopId) {
    if (stopId.empty()) return false;
    const int index = static_cast<int>(stopNames.size());
    if (!stopTable.insert(stopId, index)) return false;
    graph.addVertex();
    stopNames.push_back(stopId);
    return true; // TODO Q5
}
bool BKMove::addConnection(const std::string& fromId, const std::string& toId,
                           int minutes, int routeId) {
    int from = -1;
    int to = -1;
    if (!stopTable.find(fromId, from) || !stopTable.find(toId, to)) return false;
    return graph.addEdge(from, to, minutes, routeId); // TODO Q5
}
RouteResult BKMove::findFewestSegments(const std::string& fromId,
                                       const std::string& toId) const {
    int from = -1;
    int to = -1;
    if (!stopTable.find(fromId, from) || !stopTable.find(toId, to)) return RouteResult();
    return toRouteResult(graph.bfs(from, to)); // TODO Q5
}
RouteResult BKMove::findFastestRoute(const std::string& fromId,
                                    const std::string& toId) const {
    int from = -1;
    int to = -1;
    if (!stopTable.find(fromId, from) || !stopTable.find(toId, to)) return RouteResult();
    return toRouteResult(graph.dijkstra(from, to)); // TODO Q5
}
std::vector<ReachableStop> BKMove::findReachableStops(
    const std::string& fromId, long long maxMinutes) const {
    vector<ReachableStop> result;
    int from = -1;
    if (maxMinutes < 0 || !stopTable.find(fromId, from)) return result;
    const vector<long long> times = graph.shortestTimesFrom(from);
    for (size_t vertex = 0; vertex < times.size(); ++vertex) {
        if (static_cast<int>(vertex) == from) continue;
        if (times[vertex] < 0 || times[vertex] > maxMinutes) continue;
        result.emplace_back(stopNames[vertex], times[vertex]);
    }
    sort(result.begin(), result.end(),
              [](const ReachableStop& a, const ReachableStop& b) {
                  if (a.travelMinutes != b.travelMinutes)
                      return a.travelMinutes < b.travelMinutes;
                  return a.stopId < b.stopId;
              });
    return result; // TODO Q5
}
JourneyResult BKMove::findBestJourney(const std::string& fromId,
                                      const std::string& toId,
                                      int maxTransfers) const {
    int from = -1;
    int to = -1;
    if (maxTransfers < 0) return JourneyResult();
    if (!stopTable.find(fromId, from) || !stopTable.find(toId, to)) return JourneyResult();
    struct Label {
        int vertex;
        int route;
        int transfers;
        int parent;
    };
    typedef pair<long long, int> Entry;
    typedef pair<int, int> State;
    vector<Label> labels;
    map<State, int> fewestTransfers;
    priority_queue<Entry, vector<Entry>, greater<Entry>> pending;
    labels.push_back({from, -1, 0, -1});
    pending.push(Entry(0, 0));
    while (!pending.empty()) {
        const long long time = pending.top().first;
        const int id = pending.top().second;
        pending.pop();
        const Label current = labels[id];
        const State state(current.vertex, current.route);
        const std::map<State, int>::iterator settled = fewestTransfers.find(state);
        if (settled != fewestTransfers.end() && settled->second <= current.transfers) continue;
        fewestTransfers[state] = current.transfers;
        if (current.vertex == to) {
            JourneyResult journey;
            for (int step = id; step != -1; step = labels[step].parent) {
                journey.stopIds.push_back(stopNames[labels[step].vertex]);
                if (labels[step].parent != -1) journey.routeIds.push_back(labels[step].route);
            }
            reverse(journey.stopIds.begin(), journey.stopIds.end());
            reverse(journey.routeIds.begin(), journey.routeIds.end());
            journey.totalMinutes = time;
            return journey;
        }
        for (const Edge& edge : graph.neighbors(current.vertex)) {
            int transfers = current.transfers;
            if (current.route != -1 && current.route != edge.routeId) {
                if (transfers >= maxTransfers) continue;
                ++transfers;
            }
            const map<State, int>::iterator seen =
                fewestTransfers.find(State(edge.to, edge.routeId));
            if (seen != fewestTransfers.end() && seen->second <= transfers) continue;
            labels.push_back({edge.to, edge.routeId, transfers, id});
            pending.push(Entry(time + edge.minutes, static_cast<int>(labels.size()) - 1));
        }
    }
    return JourneyResult(); // TODO Q6
}
RouteResult BKMove::toRouteResult(const PathResult& path) const {
    RouteResult result;
    if (!path.reachable()) return result;
    for (int vertex : path.vertices) result.stopIds.push_back(stopNames[vertex]);
    result.totalMinutes = path.totalMinutes;
    return result;
}
