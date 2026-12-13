#include "BKMove.h"
#include "tests/TestUtils.h"
#include <string>
static BKMove base() {
    BKMove b;
    for(const char* id:{"A","B","C","D"}) CHECK(b.addStop(id));
    CHECK(b.addConnection("A","D",14,1));
    CHECK(b.addConnection("A","B",3,2));
    CHECK(b.addConnection("B","D",4,3));
    CHECK(b.addConnection("A","C",2,2));
    CHECK(b.addConnection("C","D",8,2));
    return b;
}
int main(int argc,char*argv[]) {
    PublicTestSuite suite("Q5 - BKMove Journey Planner");
    suite.add("Register stops and reject duplicates", [] {
        BKMove b;CHECK(b.addStop("A"));CHECK(!b.addStop("A"));
        CHECK(!b.addStop(""));CHECK(b.addStop("B"));
    });
    suite.add("Capacity is fixed", [] {
        BKMove b(2);CHECK(b.addStop("A"));CHECK(b.addStop("B"));
        CHECK(!b.addStop("C"));
        CHECK(b.findFastestRoute("A","A").totalMinutes==0);
    });
    suite.add("Unknown stops cannot be connected", [] {
        BKMove b;CHECK(b.addStop("A"));
        CHECK(!b.addConnection("A","B",1,0));
        CHECK(!b.addConnection("B","A",1,0));
    });
    suite.add("Invalid service is rejected", [] {
        BKMove b; b.addStop("A"); b.addStop("B");
        CHECK(!b.addConnection("A","A",1,0));
        CHECK(!b.addConnection("A","B",0,0));
        CHECK(!b.addConnection("A","B",1,-1));
    });
    suite.add("Fewest segments and fastest travel are different", [] {
        auto b=base();auto few=b.findFewestSegments("A","D");
        auto fast=b.findFastestRoute("A","D");
        CHECK(few.stopIds==std::vector<std::string>({"A","D"}));
        CHECK(few.totalMinutes==14);
        CHECK(fast.stopIds==std::vector<std::string>({"A","B","D"}));
        CHECK(fast.totalMinutes==7);
    });
    suite.add("Stop equals destination", [] {
        auto b=base();auto p=b.findFastestRoute("C","C");
        CHECK(p.stopIds==std::vector<std::string>({"C"}));
        CHECK(p.totalMinutes==0);
    });
    suite.add("Unknown or unreachable destination", [] {
        BKMove b;b.addStop("A");b.addStop("B");
        CHECK(!b.findFastestRoute("A","B").reachable());
        CHECK(!b.findFewestSegments("A","Z").reachable());
    });
    suite.add("Reachable stops sorted by shortest travel time", [] {
        auto b=base();auto r=b.findReachableStops("A",8);
        CHECK(r.size()==3);CHECK(r[0].stopId=="C"&&r[0].travelMinutes==2);
        CHECK(r[1].stopId=="B"&&r[1].travelMinutes==3);
        CHECK(r[2].stopId=="D"&&r[2].travelMinutes==7);
    });
    suite.add("Time budgets and source exclusion", [] {
        auto b=base();CHECK(b.findReachableStops("A",0).empty());
        CHECK(b.findReachableStops("A",-1).empty());
        CHECK(b.findReachableStops("Z",100).empty());
        auto r=b.findReachableStops("A",2);CHECK(r.size()==1);
        CHECK(r[0].stopId=="C");
    });
    suite.add("Reachable stops ties sorted by stop ID", [] {
        BKMove b;b.addStop("Z");b.addStop("B");b.addStop("A");
        b.addConnection("Z","B",3,0);b.addConnection("Z","A",3,1);
        auto r=b.findReachableStops("Z",3);CHECK(r.size()==2);
        CHECK(r[0].stopId=="A"&&r[1].stopId=="B");
    });
    return suite.run(argc,argv);
}
