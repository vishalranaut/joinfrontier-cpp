#pragma once
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
namespace joins {
struct Edge {
  unsigned a, b;
  long double lo, hi;
};
struct Plan {
  std::string tree;
  long double low, high, best, worst;
};
inline Plan optimize(const std::vector<unsigned> &rows,
                     const std::vector<Edge> &edges) {
  if (rows.empty() || rows.size() > 12)
    throw std::invalid_argument("size");
  unsigned end = 1u << rows.size();
  std::map<unsigned, Plan> dp;
  for (unsigned i = 0; i < rows.size(); i++) {
    long double n = rows[i];
    dp[1u << i] = {std::to_string(i), n, n, 0, 0};
  }
  for (auto e : edges)
    if (e.a >= rows.size() || e.b >= rows.size() || e.a == e.b ||
        !(0 <= e.lo && e.lo <= e.hi && e.hi <= 1))
      throw std::invalid_argument("edge");
  for (unsigned mask = 1; mask < end; mask++) {
    for (unsigned a = (mask - 1) & mask; a; a = (a - 1) & mask) {
      unsigned b = mask ^ a;
      if (a > b || !dp.contains(a) || !dp.contains(b))
        continue;
      const auto &x = dp.at(a);
      const auto &y = dp.at(b);
      auto lo = x.low * y.low, hi = x.high * y.high;
      bool connected = false;
      for (auto e : edges) {
        auto u = 1u << e.a, v = 1u << e.b;
        if (((a & u) && (b & v)) || ((a & v) && (b & u))) {
          lo *= e.lo;
          hi *= e.hi;
          connected = true;
        }
      }
      if (!connected)
        continue;
      auto worst = x.worst + y.worst + hi, best = x.best + y.best + lo;
      if (!dp.contains(mask) ||
          std::pair{worst, best} <
              std::pair{dp.at(mask).worst, dp.at(mask).best})
        dp[mask] = {"(" + x.tree + "," + y.tree + ")", lo, hi, best, worst};
    }
  }
  if (!dp.contains(end - 1))
    throw std::invalid_argument("disconnected");
  return dp.at(end - 1);
}
} // namespace joins
