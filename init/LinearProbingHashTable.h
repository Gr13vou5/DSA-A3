#ifndef DSA_LINEAR_PROBING_HASH_TABLE_H
#define DSA_LINEAR_PROBING_HASH_TABLE_H
#include "support/IHashTable.h"
#include <vector>

// Q1: fixed-capacity linear probing, without erase or resizing.
// Students choose the private representation and hash function.
class LinearProbingHashTable : public IHashTable {
private:
    // TODO Q1: slots, occupancy, hash function and private helpers.
public:
    explicit LinearProbingHashTable(std::size_t capacity = 101) {
        (void)capacity; // TODO Q1
    }
    bool insert(const std::string& key, int value) override {
        (void)key; (void)value;
        return false; // TODO Q1
    }
    bool find(const std::string& key, int& value) const override {
        (void)key; (void)value;
        return false; // TODO Q1
    }
};
#endif
