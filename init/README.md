# BKMove — Assignment 3: Smart Bus Journey Planner

CO2003 Data Structures and Algorithms. **This assignment is standalone.** It uses the BKMove setting from earlier assignments, but no BKMove 1 or BKMove 2 source, data file, or submission is needed.

Implement the core data structures first, then use them to complete the journey-planning application. Read the Specification Release v1.0 for the full requirements and examples.

## Six questions

| Question | Topic | Editable files | Points |
|---|---|---|---:|
| Q1 | Fixed-capacity hash table (linear probing) | `LinearProbingHashTable.h` | 1.0 |
| Q2 | Directed, weighted adjacency-list graph | `WeightedGraph.h`, `WeightedGraph.cpp` | 1.5 |
| Q3 | BFS and path reconstruction | `WeightedGraph.cpp` | 1.5 |
| Q4 | Dijkstra and single-source shortest paths | `WeightedGraph.cpp` | 2.0 |
| Q5 | Plan My Trip and Where Can I Go? | `BKMove.h`, `BKMove.cpp` | 1.5 |
| Q6 | Fastest journey with at most K line changes | `BKMove.cpp` | 2.5 |
| **Total** | | **Five editable files** | **10.0** |

Question 6 is the advanced task. The point distribution follows the Assignment 3 Specification Release v1.0.

## Build and run

Use a C++17 compiler and GNU Make. From `init/`:

```sh
make                # Display available commands
make demo           # Compile the demonstration program
./.build/demo
make q1             # Eight independent, named public test cases
make q3 TEST=4      # Run only case 4 in Q3
make q6 TEST=5      # Run only case 5 in Q6
make all            # All 55 named public cases
make clean
```

The student starter compiles before the TODOs are completed, but public tests will fail until the required methods are implemented. The public tests are checkpoints; successful submission requires satisfying the full specification, including cases not covered by the public tests.

## Provided versus student work

**Edit and submit only** these five files in the root of `init/`:

`LinearProbingHashTable.h`, `WeightedGraph.h`, `WeightedGraph.cpp`, `BKMove.h`, `BKMove.cpp`.

The supplied `support/IHashTable.h`, `support/IGraph.h`, `main.cpp`, `Makefile`, `tests/` and `README.md` are not assessment submissions. No files from previous BKMove assignments are required. Private fields and helper methods may be designed freely **inside the five allowed files**, but the provided public interfaces and result types must remain compatible. Do not create a sixth student file for submission.

`std::vector`, `std::queue`, `std::priority_queue`, `std::map` (for Q6 state), `std::string` are permitted as supporting facilities. The Q1 hash table itself must genuinely implement linear probing; `std::unordered_map` / `std::unordered_set` or an ordered map/set cannot replace it. `std::map` must not substitute for Q1. `std::priority_queue` may be used for shortest-path search.

## Problem model

- `stopId` strings are unique labels; the **Q1 hash** maps them to Graph vertex indices.
- The **Q2 graph** is directed; each connection `(from,to,minutes,routeId)` has positive integer travel time and nonnegative bus-line ID.
- Different bus lines may share the same ordered pair of stops. Inserting the same `(from,to,routeId)` updates its travel time.
- **BFS** minimizes number of edges, not minutes; **Dijkstra** minimizes total minutes.
- **Q5** exposes path queries and reachable stops within a travel-time budget (not GPS nearby stops).
- **Q6** optimizes minutes subject to at most K line changes. First boarding does not count as a change. A state must account for at least the current stop and line, not just the stop.
- There is no live ETA, schedule, waiting time, closure, GPS, or real BusMap dataset in this simplified network.

See `API_CONTRACT.md` for complete edge cases and output semantics.

## Submission and integrity

Submit the five student-editable files only, subject to the official LMS instructions. The latest LMS submission is the one used for grading. Follow the official course's academic-integrity regulations; local test scripts are not evidence that an implementation meets them.
