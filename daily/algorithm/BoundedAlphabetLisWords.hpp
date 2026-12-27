// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedAlphabetLisWords.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedAlphabetLisWords.hpp.html
#pragma once
#include <bit>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> bounded_alphabet_lis_words(int n, int m, int k) {
  constexpr int M = 998244353;
  if (n < 0 || m < 0 || m > 16 || k < 0 || k > m) {
    throw std::invalid_argument("invalid alphabet or cap");
  }
  int U = 1 << m;
  std::vector<int> id(U, -1), keys;
  for (int s = 0; s < U; ++s) {
    if (std::popcount(unsigned(s)) <= k) {
      id[s] = int(keys.size());
      keys.push_back(s);
    }
  }
  std::vector<std::vector<int>> next(keys.size());
  for (int i = 0; i < int(keys.size()); ++i) {
    for (int j = 0; j < m; ++j) {
      unsigned s = unsigned(keys[i]), atleast = s & (~0u << j);
      if (atleast) {
        s ^= atleast & -atleast;
      }
      s |= 1u << j;
      if (id[s] >= 0) {
        next[i].push_back(id[s]);
      }
    }
  }
  std::vector<int> v(keys.size());
  v[0] = 1;
  for (int t = 0; t < n; ++t) {
    std::vector<int> w(keys.size());
    for (int i = 0; i < int(keys.size()); ++i) {
      if (v[i]) {
        for (int dst : next[i]) {
          w[dst] += v[i];
          if (w[dst] >= M) {
            w[dst] -= M;
          }
        }
      }
    }
    v.swap(w);
  }
  std::vector<int> a(k + 1);
  for (int i = 0; i < int(keys.size()); ++i) {
    int p = std::popcount(unsigned(keys[i]));
    a[p] += v[i];
    if (a[p] >= M) {
      a[p] -= M;
    }
  }
  return a;
}
} // namespace eez::daily
