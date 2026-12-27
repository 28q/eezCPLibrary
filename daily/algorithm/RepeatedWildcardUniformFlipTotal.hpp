// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>

namespace eez::daily {
inline int repeated_wildcard_uniform_flip_total(std::string_view s, std::uint64_t k) {
  using I = std::int64_t;
  constexpr int M = 1000000007;
  if (s.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("pattern too long");
  }
  I single = 1;
  for (char c : s) {
    if (c == '?') {
      single = single * 2 % M;
    } else if (c != '0' && c != '1') {
      throw std::invalid_argument("invalid wildcard letter");
    }
  }
  if (s.empty() || !k) {
    return 0;
  }
  auto w = [](char a, char b) { return a == '?' || b == '?' ? 1 : 2 * (a != b); };
  I inside = 0;
  for (std::size_t i = 1; i < s.size(); ++i) {
    inside += w(s[i - 1], s[i]);
  }
  I end = w(s.front(), s.back());
  I doubled =
      (inside % M * I(k % M) + end * I((k - 1) % M) + ((s.size() > 1 || k > 1) ? end : 0)) % M;
  I ways = 1;
  for (auto e = k; e; e /= 2, single = single * single % M) {
    if (e % 2) {
      ways = ways * single % M;
    }
  }
  return int(ways * doubled % M * 250000002 % M);
}
} // namespace eez::daily
