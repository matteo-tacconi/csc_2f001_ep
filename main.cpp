#include <iostream>
#include <string>
#include "treemap.h"


int main() {
  treemap_t<std::string, double>::pair_t pair { "Tyrion", 2.0 };
  std::cout << pair.key << ": " << pair.value << "€" << std::endl;

  treemap_t<std::string, double> lookup_test;
  std::string name;

  name = "Tyrion";
  
  lookup_test.lookup(&lookup_test.root, nullptr, &name, true);
  
  name = "Jaime";
  
  lookup_test.lookup(&lookup_test.root, nullptr, &name, true);
  
  name = "Cersei";
  
  lookup_test.lookup(&lookup_test.root, nullptr, &name, true);

  treemap_t<std::string, double> map;

  map.set_at("Tyrion", 2);
  map.set_at("Jaime", 15);
  map.set_at("Cersei", 63);
  map.set_at("Tywin", 75);
  map.set_at("Kevan", 48);
  map.set_at("Lancel", 70);
  map.set_at("Alton", 54);
  map.set_at("Martyn", 32);
  map.set_at("Willem", 6);

  std::cout << map.at("Kevan") << std::endl;

  map.display();

  for (auto it = map.begin(); it.cur != nullptr; it.next()) {
    std::cout << it.cur->key << " => " << it.cur->value << std::endl;
  }

  return 0;
}