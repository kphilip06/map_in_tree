#include "TreeMap.hpp"

void TreeMap::insert(const std::string& key, const std::string& value) {
    KeyValuePair pair(key, value);
    tree.insert(pair);
}

std::string TreeMap::get(const std::string& key) {
    KeyValuePair target(key);
    KeyValuePair* result = tree.search(target);
    return result ? result->getValue() : "";
}

std::string TreeMap::deleteKey(const std::string& key) {
    KeyValuePair target(key);
    if (tree.remove(target)) {
        return "Deleted key: " + key;
    }
    return "Key not found: " + key;
}