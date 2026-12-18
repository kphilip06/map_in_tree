#ifndef TREE_MAP_HPP
#define TREE_MAP_HPP

#include <string>
#include "KeyValuePair.hpp"
#include "SplayTree.hpp"

class TreeMap {
private:
    SplayTree<KeyValuePair> tree;

public:
    TreeMap() = default;

    void insert(const std::string& key, const std::string& value);
    std::string get(const std::string& key);

    // Named deleteKey because 'delete' is a reserved C++ keyword
    std::string deleteKey(const std::string& key);
};

#endif