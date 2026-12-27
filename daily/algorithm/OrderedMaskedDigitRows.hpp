// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMaskedDigitRows.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMaskedDigitRows.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace eez::daily {
inline int ordered_masked_digit_rows(const std::vector<std::string> &rows, int radix = 10) {
  constexpr int mod = 998244353;
  if (radix < 2 || radix > 10) {
    throw std::invalid_argument("radix must be 2..10");
  }
  if (rows.empty()) {
    return 1;
  }
  if (rows.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many rows");
  }
  const auto m = rows[0].size();
  for (const auto &s : rows) {
    if (s.size() != m) {
      throw std::invalid_argument("unequal row length");
    }
    for (char c : s) {
      if (c != '?' && (c < '0' || c >= '0' + radix)) {
        throw std::invalid_argument("invalid digit");
      }
    }
  }
  int n = int(rows.size());
  using Tab = std::vector<std::vector<int>>;
  Tab suffix(n + 1, std::vector<int>(n + 1));
  for (int l = 0; l <= n; ++l) {
    for (int r = l; r <= std::min(n, l + 1); ++r) {
      suffix[l][r] = 1;
    }
  }
  for (auto c = m; c-- > 0;) {
    Tab rest(n + 1, std::vector<int>(n + 1));
    for (int l = 0; l <= n; ++l) {
      rest[l][l] = 1;
    }
    for (int digit = radix; digit-- > 0;) {
      Tab next = rest;
      for (int l = 0; l < n; ++l) {
        for (int e = l + 1; e <= n; ++e) {
          char ch = rows[e - 1][c];
          if (ch != '?' && ch != '0' + digit) {
            break;
          }
          for (int r = e; r <= n; ++r) {
            next[l][r] = int((next[l][r] + std::int64_t(suffix[l][e]) * rest[e][r]) % mod);
          }
        }
      }
      rest.swap(next);
    }
    suffix.swap(rest);
  }
  return suffix[0][n];
}
} // namespace eez::daily
