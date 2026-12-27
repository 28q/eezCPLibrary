// https://28q.github.io/eezCPLibrary/daily/algorithm/SupportedLetterAssembly.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SupportedLetterAssembly.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::string> supported_letter_assembly(const Bits &a) {
  auto [h, w] = detail::shape(a);
  bool seen[26] = {}, dep[26][26] = {};
  int deg[26] = {}, n = 0;
  for (const auto &row : a) {
    for (char c : row) {
      if (c < 'A' || c > 'Z') {
        throw std::invalid_argument("uppercase wall");
      }
      if (!seen[c - 'A']) {
        seen[c - 'A'] = true;
        ++n;
      }
    }
  }
  for (int r = 1; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int u = a[r][c] - 'A', v = a[r - 1][c] - 'A';
      if (u != v && !dep[u][v]) {
        dep[u][v] = true;
        ++deg[v];
      }
    }
  }
  std::string out;
  for (int i = 0; i < n; ++i) {
    int u = 0;
    while (u < 26 && (!seen[u] || deg[u])) {
      ++u;
    }
    if (u == 26) {
      return {};
    }
    seen[u] = false;
    out += char('A' + u);
    for (int v = 0; v < 26; ++v) {
      if (dep[u][v]) {
        --deg[v];
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
