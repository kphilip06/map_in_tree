#ifndef KEY_VALUE_PAIR_HPP
#define KEY_VALUE_PAIR_HPP

#include <string>

class KeyValuePair {
private:
    std::string key;
    std::string value;

public:
    KeyValuePair() = default;
    KeyValuePair(const std::string& k, const std::string& v = "");

    std::string getKey() const;
    std::string getValue() const;
    void setKey(const std::string& k);
    void setValue(const std::string& v);

    // Overloaded comparison operators (alphabetical order by key)
    bool operator<(const KeyValuePair& other) const;
    bool operator>(const KeyValuePair& other) const;
    bool operator<=(const KeyValuePair& other) const;
    bool operator>=(const KeyValuePair& other) const;
    bool operator==(const KeyValuePair& other) const;
    bool operator!=(const KeyValuePair& other) const;
};

#endif
