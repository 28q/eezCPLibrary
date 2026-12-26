// https://28q.github.io/eezCPLibrary/daily/algorithm/MoatLayoutTable.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoatLayoutTable.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class MoatLayoutTable {
  std::vector<int> answers_;
  static unsigned expand(unsigned m) {
    return (((m & 0x7777u) << 1) | ((m & 0xeeeeu) >> 1) | (m << 4) | (m >> 4)) & 65535u;
  }
  static unsigned fill(unsigned seeds, unsigned allowed) {
    for (;;) {
      unsigned next = (seeds | expand(seeds)) & allowed;
      if (next == seeds) {
        return seeds;
      }
      seeds = next;
    }
  }

public:
  MoatLayoutTable() : answers_(65536) {
    for (unsigned m = 1; m < 65536; ++m) {
      unsigned outside = 65535u ^ m;
      if (fill(m & (-m), m) == m && fill(outside & 0xf99fu, outside) == outside) {
        answers_[m] = 1;
      }
    }
    for (unsigned b = 1; b < 65536; b <<= 1) {
      for (unsigned m = 0; m < 65536; ++m) {
        if (!(m & b)) {
          answers_[m] += answers_[m | b];
        }
      }
    }
  }
  int count(std::uint16_t required) const { return answers_[required]; }
};
} // namespace eez::daily::board
