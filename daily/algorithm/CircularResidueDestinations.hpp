// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularResidueDestinations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularResidueDestinations.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> circular_residue_destinations(const std::vector<int> &legs, int mod,
                                                      int residue = 0) {
  using I = std::int64_t;
  if (mod <= 0) {
    throw std::invalid_argument("positive modulus required");
  }
  if (legs.size() > std::size_t(std::numeric_limits<int>::max() / 4)) {
    throw std::length_error("sequence too long");
  }
  int n = int(legs.size());
  if (!n) {
    return {};
  }
  auto norm = [&](I x) {
    I t = x % mod;
    return int(t < 0 ? t + mod : t);
  };
  std::vector<int> pref(2 * n + 1), out(n);
  for (int i = 0; i < 2 * n; ++i) {
    pref[i + 1] = norm(I(pref[i]) + legs[i % n]);
  }
  std::map<int, int> freq;
  for (int j = 1; j < n; ++j) {
    ++freq[pref[j]];
  }
  for (int i = 0; i < n; ++i) {
    auto it = freq.find(norm(I(pref[i]) + residue));
    out[i] = it == freq.end() ? 0 : it->second;
    if (n > 1) {
      auto v = freq.find(pref[i + 1]);
      if (--v->second == 0) {
        freq.erase(v);
      }
      ++freq[pref[i + n]];
    }
  }
  return out;
}
} // namespace eez::daily
