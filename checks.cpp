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

  // Both orders have the same upper cost. Only the lower estimate
  // distinguishes the better first join (relations 1 and 2).
  auto tied = optimize({10, 10, 10}, {{0, 1, 0.5L, 1}, {1, 2, 0.25L, 1}});
  assert(tied.worst == 1100 && tied.best == 150);
  assert(tied.low == 125 && tied.high == 1000);
  auto reversed = optimize({10, 10, 10}, {{2, 1, 0.25L, 1}, {1, 0, 0.5L, 1}});
  assert(reversed.tree == tied.tree && reversed.best == tied.best);
  return 0;
}
