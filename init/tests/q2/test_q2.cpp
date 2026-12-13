#include "WeightedGraph.h"
#include "tests/TestUtils.h"
static WeightedGraph graph(int n) {
    WeightedGraph g; for(int i=0;i<n;++i) CHECK(g.addVertex()==i); return g;
}
int main(int argc, char* argv[]) {
    PublicTestSuite suite("Q2 - Directed Weighted Graph");
    suite.add("Vertex indices begin at zero", [] {
        WeightedGraph g; CHECK(g.addVertex()==0); CHECK(g.addVertex()==1);
        CHECK(g.addVertex()==2);
    });
    suite.add("Directed edge appears only at source", [] {
        auto g=graph(2); CHECK(g.addEdge(0,1,5,4));
        auto a=g.neighbors(0),b=g.neighbors(1);
        CHECK(a.size()==1); CHECK(a[0].to==1); CHECK(a[0].minutes==5);
        CHECK(a[0].routeId==4); CHECK(b.empty());
    });
    suite.add("Reject invalid vertices", [] {
        auto g=graph(2); CHECK(!g.addEdge(-1,1,1,0));
        CHECK(!g.addEdge(0,2,1,0)); CHECK(g.neighbors(-1).empty());
        CHECK(g.neighbors(2).empty());
    });
    suite.add("Reject self loops, zero weights and negative IDs", [] {
        auto g=graph(2); CHECK(!g.addEdge(0,0,2,1));
        CHECK(!g.addEdge(0,1,0,1)); CHECK(!g.addEdge(0,1,-2,1));
        CHECK(!g.addEdge(0,1,2,-1)); CHECK(g.neighbors(0).empty());
    });
    suite.add("Update same from-to-route triple", [] {
        auto g=graph(2); CHECK(g.addEdge(0,1,4,2));
        CHECK(g.addEdge(0,1,9,2)); auto e=g.neighbors(0);
        CHECK(e.size()==1); CHECK(e[0].minutes==9);
    });
    suite.add("Parallel edges on different bus routes", [] {
        auto g=graph(2); CHECK(g.addEdge(0,1,4,2));
        CHECK(g.addEdge(0,1,7,3)); auto e=g.neighbors(0);
        CHECK(e.size()==2); CHECK(e[0].routeId!=e[1].routeId);
    });
    suite.add("Independent outgoing adjacency lists", [] {
        auto g=graph(3); CHECK(g.addEdge(0,1,2,0));
        CHECK(g.addEdge(1,2,3,0));
        CHECK(g.neighbors(0).size()==1); CHECK(g.neighbors(1).size()==1);
        CHECK(g.neighbors(2).empty());
    });
    suite.add("Returned neighbors must not expose mutable storage", [] {
        auto g=graph(2); CHECK(g.addEdge(0,1,5,1));
        auto e=g.neighbors(0); e[0].minutes=999;
        CHECK(g.neighbors(0)[0].minutes==5);
    });
    return suite.run(argc,argv);
}
