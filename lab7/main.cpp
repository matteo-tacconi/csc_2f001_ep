#include <iostream>
#include <map>
#include <string>
#include "treemap.h"

struct account_t {
  double balance;
  std::string note;

  account_t() : balance(0), note("") {}
  account_t(double b) : balance(b), note("") {}
};

std::ostream& operator<<(std::ostream& os, const account_t& account) {
  os << account.balance << "€";
  if (!account.note.empty()) {
    os << " (" << account.note << ")";
  }
  return os;
}

struct lanister_t {
  std::string name;

  lanister_t() : name("") {}
  lanister_t(const std::string& n) : name(n) {}
  lanister_t(const char* n) : name(n) {}

  bool operator<(const lanister_t& lanister) const {
    return this->name < lanister.name;
  }

  bool operator==(const lanister_t& lanister) const {
    return this->name == lanister.name;
  }
};

std::ostream& operator<<(std::ostream& os, const lanister_t& lanister) {
  os << lanister.name << " Lanister";
  return os;
}

int main() {

  account_t a = 42;
  a.note = "best client ever";
  std::cout << a << std::endl;


  treemap_t<lanister_t, account_t> custom_map;
  custom_map["Tyrion"] = 2;
  custom_map["Jaime"] = 15;
  custom_map["Cersei"] = 63;
  custom_map["Tywin"] = 75;
  custom_map["Kevan"] = 48;
  custom_map["Lancel"] = 70;
  custom_map["Alton"] = 54;
  custom_map["Martyn"] = 32;
  custom_map["Willem"] = 6;

  std::cout << "\n--- Custom treemap_t ---" << std::endl;
  custom_map.display();

  std::cout << "\n--- Range-based loop with structured bindings ---" << std::endl;
  for (auto& [key, value] : custom_map) {
    std::cout << key << " => " << value << std::endl;
  }


  std::map<lanister_t, account_t> map;
  map["Tyrion"] = 2;
  map["Jaime"] = 15;
  map["Cersei"] = 63;
  map["Tywin"] = 75;
  map["Kevan"] = 48;
  map["Lancel"] = 70;
  map["Alton"] = 54;
  map["Martyn"] = 32;
  map["Willem"] = 6;

  std::cout << "\n--- std::map ---" << std::endl;
  for (auto& [key, value] : map) {
    std::cout << key << " => " << value << std::endl;
  }

  return 0;
}