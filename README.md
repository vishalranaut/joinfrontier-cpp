# joinfrontier-cpp

Choose plans under uncertain cardinality.

Index plans by relation subset. Enumerate binary partitions once, reject cross joins and propagate lower and upper cardinality estimates using edge selectivity intervals. Minimize worst-case cumulative rows, breaking ties by the lower estimate. Return a fully parenthesized join order.

## Run the checks

Use G++ with C++20 on Linux with address and undefined behavior sanitizers. From the repository root run the same checks as CI.

```sh
bash verify.sh
```

## Executable example

[Source](engine.hpp) · [Full test suite](checks.cpp) · [Design decision](docs/design.md)

Compare alternative join shapes over changing relation sizes. Ensure disconnected inputs have no valid plan. The following example is the full contents of `checks.cpp`.

```cpp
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
```

## Limits

Exhaustive bushy enumeration is capped at 12 input relations. Statistics assume independent predicates. Long double arithmetic models fractional expected rows. A disconnected graph has no legal result.

## Further work

Adapt using observed sizes. See [contribution notes](CONTRIBUTING.md) and [license](LICENSE).
