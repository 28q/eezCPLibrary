#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppendRepeatPointIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AppendRepeatPointIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class AppendRepeatPointIndex {
  using U = std::uint64_t;
  struct Slice {
    U end, period;
    int value;
  };
  std::vector<Slice> steps_;
  static constexpr U limit = std::numeric_limits<U>::max();

public:
  U size() const { return steps_.empty() ? 0 : steps_.back().end; }
  void append(int x) {
    U n = size();
    if (n < limit) {
      steps_.push_back({n + 1, 0, x});
    }
  }
  void repeat(U extra) {
    U n = size();
    if (!n || !extra || n == limit) {
      return;
    }
    U r = extra > (limit - n) / n ? limit : n + n * extra;
    steps_.push_back({r, n, 0});
  }
  int at(U i) const {
    if (i >= size()) {
      throw std::out_of_range("index outside representable prefix");
    }
    for (;;) {
      auto it = std::upper_bound(steps_.begin(), steps_.end(), i,
                                 [](U k, const Slice &x) { return k < x.end; });
      if (!it->period) {
        return it->value;
      }
      i %= it->period;
    }
  }
};
} // namespace eez::daily
