# BKMove Assignment 3 — API Contract, Release v1.0

**Standalone project, C++17.** The API uses 15 public operations: 2 on `IHashTable`; 6 on `IGraph`; 7 on `BKMove` including its constructor. Constructors and the virtual destructors of framework interfaces are not counted as operations. All structs in `support/` are supplied, not student-authored APIs.

## Introduction and data flow

A traveller refers to stops by text IDs, e.g. `"S001"`, whereas Graph vertices are numbered from zero. A student-implemented linear-probing hash table maps ID to vertex index. A weighted, directed adjacency list stores service connections between stops. BFS minimizes the number of segments, Dijkstra minimizes travel time, and the advanced query finds the fastest journey subject to a transfer budget. These are new, independent records; do not import BKMove 1/2 source files.

```
Stop ID -> LinearProbingHashTable -> vertex index -> WeightedGraph
                       |                          |
                   BKMove application ---- BFS / Dijkstra
                                            |
                                limited-transfer journey
```

## Q1 — `IHashTable`, 2 required operations

```cpp
explicit LinearProbingHashTable(size_t capacity = 101);
bool insert(const string& key, int value);
bool find(const string& key, int& value) const;
```

The table uses **fixed capacity, open addressing with linear probing**. `insert` returns false for an empty key, duplicate key, or full table; a duplicate must not change the existing value. `find` returns false when a key is absent, and **must not modify its output argument when returning false**. Zero initial capacity is treated as one slot. No delete, rehash or automatic resizing is required. Expected search/insert cost is O(1) on average under suitable load; worst case is O(capacity).

## Q2 — `IGraph` representation, 3 operations

```cpp
int addVertex();
bool addEdge(int from, int to, int minutes, int routeId);
vector<Edge> neighbors(int from) const;
```

Vertex IDs are 0,1,2,... in insertion order. All edges are **directed**. Edge weights `minutes` must be strictly positive; `routeId` must be nonnegative. Reject invalid endpoints, self-loops, zero/negative weights, and negative route IDs (return false; do not modify the graph). Duplicate `(from,to,routeId)` updates that edge's weight; a different route ID may add a parallel edge between the same two vertices. `neighbors` returns the outgoing edges **by value** (invalid ID -> empty). No edge deletion, vertex deletion, blocked-stop feature or GPS coordinate representation is required.

## Q3 — BFS, 1 operation

```cpp
PathResult bfs(int source, int target) const;
```

BFS returns a valid path using the **fewest edges**, regardless of edge weights. A `PathResult` contains `vertices` and `totalMinutes` for **the edges actually used** (important for parallel edges). For a missing path or invalid endpoint, return an empty vertex vector with `totalMinutes=-1`. For `source==target` and a valid vertex, return `{source}`, 0 minutes. When several fewest-edge paths exist, any is acceptable; no lexicographic tie-break is required.

## Q4 — Dijkstra, 2 operations

```cpp
PathResult dijkstra(int source, int target) const;
vector<long long> shortestTimesFrom(int source) const;
```

Dijkstra minimizes **sum of travel minutes**, and reconstructs a valid path. Tie paths are all acceptable. `shortestTimesFrom` uses one Dijkstra run and returns a distance for every vertex; unreachable vertices are -1 and the valid source has distance 0. An invalid source yields a vector of length equal to the number of vertices, filled with -1. Use a priority queue; it is supplied by the standard library. The expected algorithmic complexity is O((V+E) log V), excluding the returned vector's initialization.

## Q5 — BKMove application, 6 operations including constructor

```cpp
explicit BKMove(size_t maxStops = 101);
bool addStop(const string& stopId);
bool addConnection(const string& from, const string& to,
                   int minutes, int routeId);
RouteResult findFewestSegments(const string& from, const string& to) const;
RouteResult findFastestRoute(const string& from, const string& to) const;
vector<ReachableStop> findReachableStops(const string& from,
                                       long long maxMinutes) const;
```

Each BKMove instance starts empty. `addStop` registers a unique, nonempty ID and must use the student's Q1 hash table; if table capacity is exhausted it returns false and must not leave a partial vertex insertion. `addConnection` validates IDs and delegates to the student's graph. Both path queries look up IDs with the hash table and use the student's BFS or Dijkstra. `RouteResult` contains `stopIds` and `totalMinutes`; segments are `stopIds.size()-1` for a reachable path, not a separate stored field. Missing/unreachable results are empty with `totalMinutes=-1`.

`findReachableStops` returns all **other** stops reachable in at most `maxMinutes` of shortest travel time. Negative budget or unknown source -> empty. It sorts results by `(travelMinutes ascending, stopId ascending)` and has no artificial max-results parameter. All computations use fixed edge travel times, **not** arrival-board ETA from BKMove 2.

### Core example

| Connection | Minutes | Route |
|---|---:|---:|
| A -> D | 14 | 1 |
| A -> B | 3 | 2 |
| B -> D | 4 | 3 |
| A -> C | 2 | 2 |
| C -> D | 8 | 2 |

- `findFewestSegments("A","D")` -> `A,D`, 14 minutes (one edge).
- `findFastestRoute("A","D")` -> `A,B,D`, 7 minutes (two edges).
- `findReachableStops("A",8)` -> `C(2), B(3), D(7)`.

## Q6 — One advanced BKMove operation

```cpp
JourneyResult findBestJourney(const string& from,
                              const string& to, int maxTransfers) const;
```

Find the **minimum travel time** among all journeys using at most `maxTransfers` changes of bus line. The first boarding is not a transfer. A change occurs between two consecutive edges with different route IDs. A segment uses one bus line; a `JourneyResult` stores `stopIds`, the `routeIds` used on **each segment**, and `totalMinutes`. For a reachable journey, `routeIds.size()+1 == stopIds.size()`. No transfers field is stored separately: count transitions between consecutive entries in `routeIds`. A missing/invalid/unreachable journey has empty lists and `totalMinutes=-1`; `source==target` returns one stop, no route IDs, time 0 when `maxTransfers>=0`. Negative budget is invalid even when source equals target.

Example: direct route 1 A -> D in 28 minutes; route 2 A -> B in 6 minutes; route 3 B -> D in 7 minutes. With K=0, choose A -> D (28); with K=1, choose A -> B -> D (13). In another graph, routes 1 and 2 both connect A -> B, taking 1 and 2 minutes, respectively, and B -> D uses route 2. With K=0, the valid solution is **route 2 from A through B to D**, despite reaching B more slowly. Therefore, considering only `dist[vertex]` discards a state needed for the optimum. A suitable state includes `(vertex, currentRoute, transfersUsed)`.

The task intentionally needs a new state model, not a new graph algorithm. Students choose their internal structures and implementation. `std::map` and `std::priority_queue` are allowed for managing search states, but may not replace the assessed Q1 hash table.

## Submission boundary, tests and grading

Only five source files can be edited and submitted: `LinearProbingHashTable.h`, `WeightedGraph.h`, `WeightedGraph.cpp`, `BKMove.h`, `BKMove.cpp`. Framework interfaces in `support/` are fixed. Public test driver follows the BKMove 1/2 convention: run `make q1` through `make q6`, `make qN TEST=k` for a named test, `make all`, and `make demo`. The grading split is **1.0 / 1.5 / 1.5 / 2.0 / 1.5 / 2.5 = 10**. Refer to the BKMove Assignment 3 Specification, Release v1.0, for the complete student-facing requirements.
