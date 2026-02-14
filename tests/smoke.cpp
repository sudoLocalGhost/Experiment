#include "vkrestor/model_registry.hpp"

#include <iostream>

int main() {
  const auto names = vkrestor::ModelNames();
  if (names.size() < 2) {
    std::cerr << "expected at least 2 models in registry\n";
    return 1;
  }
  return 0;
}
