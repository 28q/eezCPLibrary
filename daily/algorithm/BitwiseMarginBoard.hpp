// https://28q.github.io/eezCPLibrary/daily/algorithm/BitwiseMarginBoard.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BitwiseMarginBoard.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<std::vector<std::uint64_t>>>
bitwise_margin_board(const std::string &ro, const std::string &co,
                     const std::vector<std::uint64_t> &rt, const std::vector<std::uint64_t> &ct) {
  if (ro.empty() || co.empty() || ro.size() != rt.size() || co.size() != ct.size() ||
      ro.size() > std::size_t(std::numeric_limits<int>::max() - 1) / co.size()) {
    throw std::invalid_argument("margin sizes");
  }
  for (char x : ro + co) {
    if (x != 'A' && x != 'O') {
      throw std::invalid_argument("operation");
    }
  }
  int h = ro.size(), w = co.size();
  using U = std::uint64_t;
  std::vector<std::vector<U>> out(h, std::vector<U>(w));
  for (int k = 0; k < 64; ++k) {
    std::vector<int> rv(h), cv(w), fr, fc;
    for (int r = 0; r < h; ++r) {
      rv[r] = (rt[r] >> k) & 1;
      if (rv[r] == (ro[r] == 'O')) {
        fr.push_back(r);
      }
    }
    for (int c = 0; c < w; ++c) {
      cv[c] = (ct[c] >> k) & 1;
      if (cv[c] == (co[c] == 'O')) {
        fc.push_back(c);
      }
    }
    std::vector<int> a(h * w, -1);
    std::vector<bool> rowok(h), colok(w);
    auto put = [&](int r, int c, int x) {
      a[r * w + c] = x;
      if (rv[r] == x) {
        rowok[r] = true;
      }
      if (cv[c] == x) {
        colok[c] = true;
      }
    };
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        bool rowfixed = rv[r] != (ro[r] == 'O'), colfixed = cv[c] != (co[c] == 'O');
        if (rowfixed && colfixed && rv[r] != cv[c]) {
          return std::nullopt;
        }
        if (rowfixed || colfixed) {
          put(r, c, rowfixed ? rv[r] : cv[c]);
        }
      }
    }
    if (fr.size() >= 2 && fc.size() >= 2) {
      for (std::size_t i = 0; i < fr.size(); ++i) {
        for (std::size_t j = 0; j < fc.size(); ++j) {
          put(fr[i], fc[j], (i + j) % 2);
        }
      }
    } else if (fr.size() == 1) {
      int r = fr[0];
      for (int c : fc) {
        put(r, c, colok[c] ? rv[r] : cv[c]);
      }
    } else if (fc.size() == 1) {
      int c = fc[0];
      for (int r : fr) {
        put(r, c, rowok[r] ? cv[c] : rv[r]);
      }
    }
    if (std::find(rowok.begin(), rowok.end(), false) != rowok.end() ||
        std::find(colok.begin(), colok.end(), false) != colok.end()) {
      return std::nullopt;
    }
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (a[r * w + c]) {
          out[r][c] |= U(1) << k;
        }
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
