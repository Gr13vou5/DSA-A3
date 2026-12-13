#include "BKMove.h"
#include "tests/TestUtils.h"
#include <string>
static void stops(BKMove& b) {
    for (const char* s:{"A","B","C","D","E"}) CHECK(b.addStop(s));
}
static BKMove example() {
    BKMove b;stops(b);
    CHECK(b.addConnection("A","D",28,1));
    CHECK(b.addConnection("A","B",6,2));
    CHECK(b.addConnection("B","D",7,3));
    return b;
}
static void checkShape(const JourneyResult& j) {
    CHECK(j.reachable());
    CHECK(j.routeIds.size()+1==j.stopIds.size());
    CHECK(j.totalMinutes>=0);
}
int main(int argc,char*argv[]) {
    PublicTestSuite suite("Q6 - Fastest Journey with Limited Transfers");
    suite.add("Zero transfers means stay on one bus line", [] {
        auto b=example();auto j=b.findBestJourney("A","D",0);
        checkShape(j);CHECK(j.stopIds==std::vector<std::string>({"A","D"}));
        CHECK(j.routeIds==std::vector<int>({1}));CHECK(j.totalMinutes==28);
    });
    suite.add("One transfer may be faster", [] {
        auto b=example();auto j=b.findBestJourney("A","D",1);
        checkShape(j);CHECK(j.stopIds==std::vector<std::string>({"A","B","D"}));
        CHECK(j.routeIds==std::vector<int>({2,3}));CHECK(j.totalMinutes==13);
    });
    suite.add("Starting boarding is not a transfer", [] {
        BKMove b;stops(b);b.addConnection("A","B",3,42);
        auto j=b.findBestJourney("A","B",0);
        checkShape(j);CHECK(j.routeIds==std::vector<int>({42}));
        CHECK(j.totalMinutes==3);
    });
    suite.add("Continuing same line across edges costs no transfers", [] {
        BKMove b;stops(b);b.addConnection("A","B",2,7);
        b.addConnection("B","D",3,7);
        auto j=b.findBestJourney("A","D",0);
        checkShape(j);CHECK(j.stopIds.size()==3);CHECK(j.totalMinutes==5);
        CHECK(j.routeIds==std::vector<int>({7,7}));
    });
    suite.add("Same stop reached via different lines must remain distinct", [] {
        BKMove b;stops(b);b.addConnection("A","B",1,1);
        b.addConnection("A","B",2,2);b.addConnection("B","D",1,2);
        auto j=b.findBestJourney("A","D",0);
        checkShape(j);CHECK(j.totalMinutes==3);
        CHECK(j.routeIds==std::vector<int>({2,2}));
    });
    suite.add("Two transfers can beat a one-transfer route", [] {
        BKMove b;stops(b);
        b.addConnection("A","D",40,1);b.addConnection("A","B",2,1);
        b.addConnection("B","D",18,2);
        b.addConnection("B","C",2,2);b.addConnection("C","D",2,3);
        CHECK(b.findBestJourney("A","D",0).totalMinutes==40);
        CHECK(b.findBestJourney("A","D",1).totalMinutes==20);
        CHECK(b.findBestJourney("A","D",2).totalMinutes==6);
    });
    suite.add("Negative transfer budget is invalid", [] {
        auto b=example();auto j=b.findBestJourney("A","D",-1);
        CHECK(!j.reachable());CHECK(j.totalMinutes==-1);
    });
    suite.add("Source equals target is a zero-minute trip", [] {
        auto b=example();auto j=b.findBestJourney("A","A",0);
        checkShape(j);CHECK(j.stopIds==std::vector<std::string>({"A"}));
        CHECK(j.routeIds.empty());CHECK(j.totalMinutes==0);
    });
    suite.add("Unknown endpoints and unreachable destination", [] {
        auto b=example();CHECK(!b.findBestJourney("Z","D",1).reachable());
        CHECK(!b.findBestJourney("A","Z",1).reachable());
        CHECK(!b.findBestJourney("D","A",1).reachable());
    });
    suite.add("Update only specified service on a parallel edge", [] {
        BKMove b;stops(b);b.addConnection("A","B",5,1);
        b.addConnection("A","B",7,2);b.addConnection("A","B",1,2);
        b.addConnection("B","D",1,2);
        auto j=b.findBestJourney("A","D",0);
        checkShape(j);CHECK(j.totalMinutes==2);
        CHECK(j.routeIds==std::vector<int>({2,2}));
    });
    suite.add("Large budget behaves like unconstrained journey", [] {
        auto b=example();CHECK(b.findBestJourney("A","D",99999).totalMinutes==13);
    });
    suite.add("Cycle and directed edges do not invent reverse journeys", [] {
        BKMove b;stops(b);b.addConnection("A","B",1,1);
        b.addConnection("B","A",1,1);b.addConnection("B","C",4,2);
        CHECK(b.findBestJourney("A","C",1).totalMinutes==5);
        CHECK(!b.findBestJourney("C","A",1).reachable());
    });
    suite.add("Travel time is objective, transfers are a constraint", [] {
        BKMove b;stops(b);b.addConnection("A","D",30,9);
        b.addConnection("A","B",2,1);b.addConnection("B","C",3,1);
        b.addConnection("C","D",4,2);
        CHECK(b.findBestJourney("A","D",0).totalMinutes==30);
        CHECK(b.findBestJourney("A","D",1).totalMinutes==9);
    });
    return suite.run(argc,argv);
}
