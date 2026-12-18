#include <iostream>
#include "src\treemap.h"

int main() {
  TreeMap map;

  // Insert key-value pairs into the tree map
  map.insert("keyOne", "valueOne");
  map.insert("keyTwo", "valueTwo");
  map.insert("keyThree", "valueThree");

  // Prints out valueOne
  std::cout << map.get("keyOne") << "\n";

  // Prints out valueThree
  std::cout << map.get("keyThree") << "\n";

  // Prints out an empty string
  std::cout << map.get("keyDoesNotExist") << "\n";

  // Deletes the key-value pair from the tree map
  std::cout << map.deleteKey("keyOne") << "\n";
  std::cout << map.get("keyOne") << "\n";

  return 0;
}