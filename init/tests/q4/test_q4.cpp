#include "WeightedGraph.h"
#include "tests/TestUtils.h"
static WeightedGraph graph(int n) {WeightedGraph g;for(int i=0;i<n;++i)g.addVertex();return g;}
int main(int argc,char*argv[]) {
    PublicTestSuite suite("Q4 - Dijkstra Shortest Travel Time");
    suite.add("Source equals target", [] {
        auto g=graph(1);auto p=g.dijkstra(0,0);
        CHECK(p.vertices==std::vector<int>({0})); CHECK(p.totalMinutes==0);
    });
    suite.add("Fastest is not necessarily fewest segments", [] {
        auto g=graph(3);g.addEdge(0,2,20,0);g.addEdge(0,1,3,1);g.addEdge(1,2,4,1);
        auto p=g.dijkstra(0,2);CHECK(p.vertices==std::vector<int>({0,1,2}));
        CHECK(p.totalMinutes==7);
    });
    suite.add("Parallel routes choose lower travel time", [] {
        auto g=graph(2);g.addEdge(0,1,20,0);g.addEdge(0,1,3,1);
        CHECK(g.dijkstra(0,1).totalMinutes==3);
    });
    suite.add("Edge update changes shortest path", [] {
        auto g=graph(3);g.addEdge(0,1,1,2);g.addEdge(1,2,1,2);
        g.addEdge(0,2,4,3);CHECK(g.dijkstra(0,2).totalMinutes==2);
        g.addEdge(0,2,1,3);CHECK(g.dijkstra(0,2).totalMinutes==1);
    });
    suite.add("Unreachable and invalid endpoints", [] {
        auto g=graph(3);g.addEdge(0,1,3,1);
        CHECK(!g.dijkstra(0,2).reachable()); CHECK(!g.dijkstra(3,1).reachable());
    });
    suite.add("One-to-all distance vector", [] {
        auto g=graph(4);g.addEdge(0,1,6,1);g.addEdge(0,2,2,1);
        g.addEdge(2,1,1,1);auto d=g.shortestTimesFrom(0);
        CHECK(d.size()==4);CHECK(d[0]==0&&d[1]==3&&d[2]==2&&d[3]==-1);
    });
    suite.add("Invalid source gives all -1", [] {
        auto g=graph(3);auto d=g.shortestTimesFrom(-1);
        CHECK(d==std::vector<long long>({-1,-1,-1}));
    });
    suite.add("Stale priority queue entries and cycles", [] {
        auto g=graph(4);g.addEdge(0,1,10,0);g.addEdge(0,2,2,0);
        g.addEdge(2,1,1,0);g.addEdge(1,3,1,0);g.addEdge(3,2,1,0);
        CHECK(g.dijkstra(0,3).totalMinutes==4);
    });
    return suite.run(argc,argv);
}
