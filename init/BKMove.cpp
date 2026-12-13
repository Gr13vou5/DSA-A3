#include "BKMove.h"

BKMove::BKMove(std::size_t maxStops) { (void)maxStops; } // TODO Q5
bool BKMove::addStop(const std::string& stopId) {
    (void)stopId;
    return false; // TODO Q5
}
bool BKMove::addConnection(const std::string& fromId, const std::string& toId,
                           int minutes, int routeId) {
    (void)fromId; (void)toId; (void)minutes; (void)routeId;
    return false; // TODO Q5
}
RouteResult BKMove::findFewestSegments(const std::string& fromId,
                                       const std::string& toId) const {
    (void)fromId; (void)toId;
    return RouteResult(); // TODO Q5
}
RouteResult BKMove::findFastestRoute(const std::string& fromId,
                                    const std::string& toId) const {
    (void)fromId; (void)toId;
    return RouteResult(); // TODO Q5
}
std::vector<ReachableStop> BKMove::findReachableStops(
    const std::string& fromId, long long maxMinutes) const {
    (void)fromId; (void)maxMinutes;
    return {}; // TODO Q5
}
JourneyResult BKMove::findBestJourney(const std::string& fromId,
                                      const std::string& toId,
                                      int maxTransfers) const {
    (void)fromId; (void)toId; (void)maxTransfers;
    return JourneyResult(); // TODO Q6
}
