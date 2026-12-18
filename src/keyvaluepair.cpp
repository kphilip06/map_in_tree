#include "keyvaluepair.hpp"

KeyValuePair::KeyValuePair(const std::string& k, const std::string& v)
    : key(k), value(v) {}

std::string KeyValuePair::getKey() const {
   return key;
}

std::string KeyValuePair::getValue() const {
   return value;
}

void KeyValuePair::setKey(const std::string& k) {
   key = k;
}

void KeyValuePair::setValue(const std::string& v) {
   value = v;
}

bool KeyValuePair::operator<(const KeyValuePair& other) const {
   return key < other.key;
}

bool KeyValuePair::operator>(const KeyValuePair& other) const {
   return key > other.key;
}

bool KeyValuePair::operator<=(const KeyValuePair& other) const {
   return key <= other.key;
}

bool KeyValuePair::operator>=(const KeyValuePair& other) const {
   return key >= other.key;
}

bool KeyValuePair::operator==(const KeyValuePair& other) const {
   return key == other.key;
}

bool KeyValuePair::operator!=(const KeyValuePair& other) const {
   return key != other.key;
}