#include "engine.hpp"
#include <cassert>
int main() {
  using namespace joins;
  for (unsigned n = 1; n < 150; n++) {
    auto p = optimize({5, n, 16}, {{0, 1, 0.1L, 0.2L}, {1, 2, 0.2L, 0.5L}});
    long double ref =
        std::min(5 * n * 0.2L, n * 16 * 0.5L) + 5 * n * 16 * 0.2L * 0.5L;
    assert(std::abs(p.worst - ref) < 1e-9L);
    assert(p.best <= p.worst);
  }
  auto p = optimize({2, 3, 4, 5}, {{0, 1, 1, 1}, {2, 3, 1, 1}, {1, 2, 1, 1}});
  assert(p.worst == 146);
  try {
    optimize({4, 8}, {});
    assert(false);
  } catch (const std::invalid_argument &) {
  };
  return 0;
}
