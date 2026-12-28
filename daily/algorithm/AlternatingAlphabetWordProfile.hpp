// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingAlphabetWordProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingAlphabetWordProfile.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <bit>
namespace eez::daily {
struct AlternatingAlphabetWords {
  int total = 0;
  std::vector<int> ending;
};
inline AlternatingAlphabetWords alternating_alphabet_word_profile(std::uint64_t n, int d) {
  if (d < 0) {
    throw std::invalid_argument("negative alphabet size");
  }
  constexpr int M = 1000000007;
  AlternatingAlphabetWords out{n == 0 ? 1 : 0, std::vector<int>(d)};
  if (n == 0 || d == 0) {
    return out;
  }
  if (n == 1) {
    std::fill(out.ending.begin(), out.ending.end(), 1);
    out.total = d % M;
    return out;
  }
  if (d == 1) {
    return out;
  }
  if (d == 2) {
    out.ending = {1, 1};
    out.total = 2;
    return out;
  }
  std::vector<int> v(d, 1);
  auto e = n - 1;
  if (static_cast<long double>(e) <= static_cast<long double>(d) * d * std::bit_width(e)) {
    std::vector<int> next(d);
    while (e--) {
      int sum = 0;
      for (int i = 0; i < d; ++i) {
        next[i] = sum;
        sum += v[d - 1 - i];
        if (sum >= M) {
          sum -= M;
        }
      }
      v.swap(next);
    }
  } else {
    using Matrix = std::vector<std::vector<int>>;
    Matrix a(d, std::vector<int>(d));
    for (int i = 0; i < d; ++i) {
      for (int j = d - i; j < d; ++j) {
        a[i][j] = 1;
      }
    }
    while (e) {
      if (e & 1) {
        std::vector<int> y(d);
        for (int i = 0; i < d; ++i) {
          for (int j = 0; j < d; ++j) {
            y[i] = int((y[i] + std::int64_t(a[i][j]) * v[j]) % M);
          }
        }
        v.swap(y);
      }
      e >>= 1;
      if (!e) {
        break;
      }
      Matrix b(d, std::vector<int>(d));
      for (int i = 0; i < d; ++i) {
        for (int k = 0; k < d; ++k) {
          if (a[i][k]) {
            for (int j = 0; j < d; ++j) {
              b[i][j] = int((b[i][j] + std::int64_t(a[i][k]) * a[k][j]) % M);
            }
          }
        }
      }
      a.swap(b);
    }
  }
  for (int j = 0; j < d; ++j) {
    out.ending[j] = (v[j] + v[d - 1 - j]) % M;
    out.total = (out.total + out.ending[j]) % M;
  }
  return out;
}
} // namespace eez::daily
