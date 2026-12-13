#ifndef DSA_I_HASH_TABLE_H
#define DSA_I_HASH_TABLE_H
#include <cstddef>
#include <string>

// Q1: key -> vertex index; fixed capacity and unique nonempty keys.
class IHashTable {
public:
    virtual ~IHashTable() {}
    virtual bool insert(const std::string& key, int value) = 0;
    virtual bool find(const std::string& key, int& value) const = 0;
};
#endif
