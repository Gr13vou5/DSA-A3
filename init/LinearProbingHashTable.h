#ifndef DSA_LINEAR_PROBING_HASH_TABLE_H
#define DSA_LINEAR_PROBING_HASH_TABLE_H
#include "support/IHashTable.h"
#include <vector>

using namespace std;
// Q1: fixed-capacity linear probing, without erase or resizing.
// Students choose the private representation and hash function.
class LinearProbingHashTable : public IHashTable {
private:
    // TODO Q1: slots, occupancy, hash function and private helpers.
    vector<std::string> keys;
    vector<int> values;
    vector<bool> occupied;
    size_t count;

    size_t homeSlot(const string& key) const {
        unsigned long long hash = 14695981039346656037ULL;
        for (unsigned char ch : key) {
            hash ^= ch;
            hash *= 1099511628211ULL;
        }
        return static_cast<size_t>(hash % keys.size());
    }
public:
    explicit LinearProbingHashTable(std::size_t capacity = 101) : count(0) {
        const size_t slots = capacity == 0 ? 1 : capacity;
        keys.assign(slots, std::string());
        values.assign(slots, 0);
        occupied.assign(slots, false);
    }
    bool insert(const std::string& key, int value) override {
        if (key.empty() || count == keys.size()) return false;
        const size_t capacity = keys.size();
        size_t index = homeSlot(key);
        for (size_t step = 0; step < capacity; ++step) {
            if (!occupied[index]) {
                keys[index] = key;
                values[index] = value;
                occupied[index] = true;
                ++count;
                return true;
            }
            if (keys[index] == key) return false;
            index = (index + 1) % capacity;
        }
        return false;
    }
    bool find(const std::string& key, int& value) const override {
        if (key.empty()) return false;
        const size_t capacity = keys.size();
        size_t index = homeSlot(key);
        for (size_t step = 0; step < capacity; ++step) {
            if (!occupied[index]) return false;
            if (keys[index] == key) {
                value = values[index];
                return true;
            }
            index = (index + 1) % capacity;
        }
        return false;
    }
};
#endif
