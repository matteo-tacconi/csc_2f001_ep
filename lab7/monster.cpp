#include <iostream>
#include <string>
#include <vector>

struct monster_t {
  std::string name;
  int hp;
};

std::ostream& operator<<(std::ostream& os, const monster_t& m) {
  os << m.name << " (" << m.hp << " HP)";
  return os;
}

int main() {
  monster_t p { "Pikachu", 100 };
  std::cout << p << std::endl;

  std::vector<monster_t> army;
  for (int i = 0; i < 10; ++i) {
    army.push_back(monster_t { "Pikachu-" + std::to_string(i), 100 });
  }

  for (auto& monster : army) {
    std::cout << monster << std::endl;
  }

  return 0;
}