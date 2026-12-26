#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingOrXorLeaves.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingOrXorLeaves.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class AlternatingOrXorLeaves {
  int n_;
  std::vector<std::uint32_t> t_;

public:
  explicit AlternatingOrXorLeaves(const std::vector<std::uint32_t> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    if (!std::has_single_bit(a.size())) {
      throw std::invalid_argument("length must be a positive power of two");
    }
    n_ = static_cast<int>(a.size());
    t_.resize(2 * a.size());
    std::copy(a.begin(), a.end(), t_.begin() + n_);
    bool is_or = true;
    for (int width = n_ / 2; width; width /= 2) {
      for (int i = width; i < 2 * width; ++i) {
        t_[i] = is_or ? (t_[2 * i] | t_[2 * i + 1]) : (t_[2 * i] ^ t_[2 * i + 1]);
      }
      is_or = !is_or;
    }
  }
  std::uint32_t assign(int i, std::uint32_t x) {
    if (i < 0 || i >= n_) {
      throw std::out_of_range("invalid leaf");
    }
    int j = n_ + i;
    t_[j] = x;
    bool is_or = true;
    while (j > 1) {
      j /= 2;
      t_[j] = is_or ? (t_[2 * j] | t_[2 * j + 1]) : (t_[2 * j] ^ t_[2 * j + 1]);
      is_or = !is_or;
    }
    return value();
  }
  std::uint32_t value() const { return t_[1]; }
};
} // namespace eez::daily
