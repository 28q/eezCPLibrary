// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPairMinimumSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPairMinimumSum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <numeric>
#include <utility>
namespace eez::daily {
inline int periodic_pair_minimum_sum(const std::vector<int> &a, const std::vector<int> &b,
                                     std::uint64_t k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (b.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty() || b.empty()) {
    throw std::invalid_argument("empty period");
  }
  using I = std::int64_t;
  constexpr I M = 998244353;
  auto norm = [](I x) {
    x %= 998244353;
    return x < 0 ? x + 998244353 : x;
  };
  int n = int(a.size()), m = int(b.size()), g = std::gcd(n, m), len = m / g;
  std::vector<int> pos(m), begin(m), ci(n), cj(m);
  int it = 0;
  for (int s = 0; s < g; ++s) {
    int z = s;
    for (int t = 0; t < len; ++t) {
      pos[z] = it++;
      begin[z] = s * len;
      z = (z + n) % m;
    }
  }
  std::iota(ci.begin(), ci.end(), 0);
  std::iota(cj.begin(), cj.end(), 0);
  std::sort(ci.begin(), ci.end(), [&](int x, int y) { return a[x] < a[y]; });
  std::sort(cj.begin(), cj.end(), [&](int x, int y) { return b[x] < b[y]; });
  std::vector<int> cnt(m + 1);
  std::vector<I> sum(m + 1);
  auto pref = [&](int r) {
    int c = 0;
    I s = 0;
    for (; r; r -= r & -r) {
      c += cnt[r];
      s = (s + sum[r]) % M;
    }
    return std::pair{c, s};
  };
  int p = 0;
  I ans = 0;
  for (int i : ci) {
    while (p < m && b[cj[p]] <= a[i]) {
      int u = cj[p++];
      for (std::size_t t = pos[u] + 1; t < cnt.size(); t += t & -t) {
        ++cnt[t];
        sum[t] = norm(sum[t] + b[u]);
      }
    }
    if (std::uint64_t(i) >= k) {
      continue;
    }
    auto steps = (k - 1 - i) / n + 1;
    int u = i % m, l = begin[u], e = l + len, st = pos[u], rem = int(steps % len);
    auto part = [&](int l1, int r1) {
      auto [c, s] = pref(r1);
      auto [d, v] = pref(l1);
      return norm(s - v + I(r1 - l1 - c + d) * a[i]);
    };
    int t = std::min(rem, e - st);
    ans = (ans + I((steps / len) % M) * part(l, e) + part(st, st + t) + part(l, l + rem - t)) % M;
  }
  return int(ans);
}
} // namespace eez::daily
