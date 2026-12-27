// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowDominoColorings.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowDominoColorings.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint32_t two_row_domino_colorings(const std::string &blocks, std::uint32_t k,
                                              std::uint32_t mod) {
  if (!mod) {
    throw std::invalid_argument("modulus");
  }
  using U = std::uint64_t;
  for (char x : blocks) {
    if (x != 'H' && x != 'V') {
      throw std::invalid_argument("blocks");
    }
  }
  if (blocks.empty()) {
    return 1 % mod;
  }
  if (k == 0) {
    return 0;
  }
  if (k == 1) {
    return (blocks == "V") ? 1 % mod : 0;
  }
  U K = k, a = (blocks.front() == 'V' ? K : K * (K - 1)) % mod;
  for (std::size_t i = 1; i < blocks.size(); ++i) {
    bool x = blocks[i - 1] == 'H', y = blocks[i] == 'H';
    U f = !x && !y  ? K - 1
          : !x && y ? (K - 1) * (K - 2)
          : x && !y ? K - 2
                    : (K - 2) * (K - 2) + (K - 1);
    a = a * (f % mod) % mod;
  }
  return a;
}
} // namespace eez::daily::board
