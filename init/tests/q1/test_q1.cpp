#include "LinearProbingHashTable.h"
#include "tests/TestUtils.h"
#include <string>
int main(int argc, char* argv[]) {
    PublicTestSuite suite("Q1 - Linear Probing Hash Table");
    suite.add("Insert and find a key", [] {
        LinearProbingHashTable h(7); int x = -1;
        CHECK(h.insert("A", 42)); CHECK(h.find("A", x)); CHECK(x == 42);
    });
    suite.add("Absent key leaves output unchanged", [] {
        LinearProbingHashTable h(5); int x = 17;
        CHECK(!h.find("Z", x)); CHECK(x == 17);
    });
    suite.add("Duplicate insertion does not replace value", [] {
        LinearProbingHashTable h(5); int x = -1;
        CHECK(h.insert("S01", 1)); CHECK(!h.insert("S01", 2));
        CHECK(h.find("S01", x)); CHECK(x == 1);
    });
    suite.add("Collision in a one-slot table", [] {
        LinearProbingHashTable h(1); int x = 0;
        CHECK(h.insert("A", 5)); CHECK(!h.insert("B", 8));
        CHECK(h.find("A", x)); CHECK(x == 5);
    });
    suite.add("Fill, reject overflow, and retain entries", [] {
        LinearProbingHashTable h(3); int x = -1;
        CHECK(h.insert("A", 1)); CHECK(h.insert("B", 2));
        CHECK(h.insert("C", 3)); CHECK(!h.insert("D", 4));
        CHECK(h.find("B", x)); CHECK(x == 2);
    });
    suite.add("Empty key is invalid", [] {
        LinearProbingHashTable h(2); int x = 50;
        CHECK(!h.insert("", 3)); CHECK(!h.find("", x)); CHECK(x == 50);
    });
    suite.add("Capacity zero still supports one element", [] {
        LinearProbingHashTable h(0); int x = 0;
        CHECK(h.insert("A", -3)); CHECK(h.find("A", x)); CHECK(x == -3);
        CHECK(!h.insert("B", 5));
    });
    suite.add("Many independent keys and wrap-around", [] {
        LinearProbingHashTable h(100);
        for (int i = 0; i < 100; ++i) CHECK(h.insert("STOP"+std::to_string(i), i*7));
        for (int i = 99; i >= 0; --i) {
            int value = -1; CHECK(h.find("STOP"+std::to_string(i), value));
            CHECK(value == i*7);
        }
        CHECK(!h.insert("LAST", 1));
    });
    return suite.run(argc, argv);
}
