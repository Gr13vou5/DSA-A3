#ifndef BKMOVE_A3_BKMOVE_H
#define BKMOVE_A3_BKMOVE_H
#include <cstddef>
#include <string>
#include <vector>
#include "LinearProbingHashTable.h"
#include "WeightedGraph.h"

using namespace std;

struct RouteResult {
    std::vector<std::string> stopIds;
    long long totalMinutes;
    RouteResult() : totalMinutes(-1) {}
    bool reachable() const { return !stopIds.empty(); }
};

struct ReachableStop {
    std::string stopId;
    long long travelMinutes;
    ReachableStop(std::string id, long long minutes)
        : stopId(id), travelMinutes(minutes) {}
};

// Route IDs refer to the bus line used on each successive edge.
struct JourneyResult {
    std::vector<std::string> stopIds;
    std::vector<int> routeIds;
    long long totalMinutes;
    JourneyResult() : totalMinutes(-1) {}
    bool reachable() const { return !stopIds.empty(); }
};

class BKMove {
private:
    // TODO Q5-Q6: store stops, the required hash table and graph.
    // Students decide their private attributes and helper methods.
    LinearProbingHashTable stopTable;
    WeightedGraph graph;
    vector<string> stopNames;
    RouteResult toRouteResult(const PathResult& path) const;
public:
    explicit BKMove(std::size_t maxStops = 101);
    bool addStop(const std::string& stopId);
    bool addConnection(const std::string& fromId, const std::string& toId,
                       int minutes, int routeId);
    RouteResult findFewestSegments(const std::string& fromId,
                                   const std::string& toId) const;
    RouteResult findFastestRoute(const std::string& fromId,
                                const std::string& toId) const;
    std::vector<ReachableStop> findReachableStops(
        const std::string& fromId, long long maxMinutes) const;
    JourneyResult findBestJourney(const std::string& fromId,
                                  const std::string& toId,
                                  int maxTransfers) const;
};
#endif
