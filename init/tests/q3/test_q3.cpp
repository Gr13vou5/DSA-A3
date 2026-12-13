#include "WeightedGraph.h"
#include "tests/TestUtils.h"
static WeightedGraph graph(int n) {
    WeightedGraph g; for(int i=0;i<n;++i) g.addVertex(); return g;
}
int main(int argc,char*argv[]) {
    PublicTestSuite suite("Q3 - BFS Shortest Segment Count");
    suite.add("Source equals target", [] {
        auto g=graph(1);auto p=g.bfs(0,0);
        CHECK(p.vertices==std::vector<int>({0})); CHECK(p.totalMinutes==0);
    });
    suite.add("Direct path", [] {
        auto g=graph(2);g.addEdge(0,1,8,0);auto p=g.bfs(0,1);
        CHECK(p.vertices==std::vector<int>({0,1})); CHECK(p.totalMinutes==8);
    });
    suite.add("Prefer fewer edges even if slower", [] {
        auto g=graph(3);g.addEdge(0,2,100,1);g.addEdge(0,1,1,2);g.addEdge(1,2,1,2);
        auto p=g.bfs(0,2); CHECK(p.vertices==std::vector<int>({0,2}));
        CHECK(p.totalMinutes==100);
    });
    suite.add("Unreachable returns empty", [] {
        auto g=graph(3);g.addEdge(0,1,2,0); auto p=g.bfs(0,2);
        CHECK(!p.reachable()); CHECK(p.totalMinutes==-1);
    });
    suite.add("Directed reverse route is not automatic", [] {
        auto g=graph(2);g.addEdge(0,1,2,0);CHECK(!g.bfs(1,0).reachable());
    });
    suite.add("Invalid source or target", [] {
        auto g=graph(3);CHECK(!g.bfs(-1,1).reachable());
        CHECK(!g.bfs(0,3).reachable());
    });
    suite.add("Cycle does not cause repeated visits", [] {
        auto g=graph(4);g.addEdge(0,1,1,0);g.addEdge(1,2,1,0);
        g.addEdge(2,0,1,0);g.addEdge(2,3,1,0);
        auto p=g.bfs(0,3);CHECK(p.vertices==std::vector<int>({0,1,2,3}));
    });
    suite.add("Parallel-edge BFS retains time of actual traversed edge", [] {
        auto g=graph(2);g.addEdge(0,1,20,1);g.addEdge(0,1,2,2);
        auto p=g.bfs(0,1);CHECK(p.vertices==std::vector<int>({0,1}));
        CHECK(p.totalMinutes==2||p.totalMinutes==20);
    });
    return suite.run(argc,argv);
}
