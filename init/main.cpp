#include "BKMove.h"
#include <iostream>

static void printRoute(const RouteResult& path) {
    if (!path.reachable()) {
        std::cout << "No route\n";
        return;
    }
    for (std::size_t i = 0; i < path.stopIds.size(); ++i) {
        if (i) std::cout << " -> ";
        std::cout << path.stopIds[i];
    }
    std::cout << " | " << path.totalMinutes << " minutes\n";
}

int main() {
    // Teaching network, not live traffic data.
    BKMove app;
    for (const char* id : {"A", "B", "C", "D"}) app.addStop(id);
    app.addConnection("A", "D", 14, 1);
    app.addConnection("A", "B", 3, 2);
    app.addConnection("B", "D", 4, 3);
    app.addConnection("A", "C", 2, 2);
    app.addConnection("C", "D", 8, 2);

    std::cout << "Fewest segments: ";
    printRoute(app.findFewestSegments("A", "D"));
    std::cout << "Fastest route: ";
    printRoute(app.findFastestRoute("A", "D"));
    std::cout << "Reachable in 8 minutes:";
    for (const auto& stop : app.findReachableStops("A", 8))
        std::cout << " " << stop.stopId << "(" << stop.travelMinutes << ")";
    std::cout << "\n";
    for (int transfers = 0; transfers <= 1; ++transfers) {
        const JourneyResult journey = app.findBestJourney("A", "D", transfers);
        std::cout << "Max transfers " << transfers << ": ";
        if (!journey.reachable()) { std::cout << "No journey\n"; continue; }
        for (std::size_t i = 0; i < journey.stopIds.size(); ++i) {
            if (i) std::cout << " -> ";
            std::cout << journey.stopIds[i];
        }
        std::cout << " | " << journey.totalMinutes << " minutes\n";
    }
}
