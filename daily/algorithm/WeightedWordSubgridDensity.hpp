// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedWordSubgridDensity.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedWordSubgridDensity.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include <numeric>
#include <set>
namespace eez::daily::board {
struct WordSubgridRatio {
  std::int64_t numerator, denominator, count;
};
inline WordSubgridRatio weighted_word_subgrid_density(const Bits &a,
                                                      const std::vector<std::string> &words) {
  auto [h, w] = detail::shape(a);
  if (h <= 0 || w <= 0 || h > 100 || w > 100) {
    throw std::invalid_argument("word board");
  }
  auto letter = [](char c) {
    if (c < 'A' || c > 'Z') {
      throw std::invalid_argument("alphabet");
    }
    return c - 'A';
  };
  for (auto &row : a) {
    for (char c : row) {
      letter(c);
    }
  }
  struct Node {
    std::array<int, 26> ch{};
    int score = 0;
    bool word = false;
  };
  std::vector<Node> tr(1);
  int total = 0;
  for (auto s : words) {
    if (s.empty() || s.size() > 5000 || total + int(s.size()) > 5000) {
      throw std::invalid_argument("dictionary");
    }
    total += s.size();
    for (int d = 0; d < 2; ++d) {
      int u = 0;
      for (char c : s) {
        int t = letter(c), v = tr[u].ch[t];
        if (!v) {
          v = int(tr.size());
          tr[u].ch[t] = v;
          tr.emplace_back();
        }
        u = v;
      }
      if (d == 0) {
        if (tr[u].word) {
          throw std::invalid_argument("duplicate word");
        }
        tr[u].word = true;
      }
      tr[u].score += int(s.size());
      std::reverse(s.begin(), s.end());
    }
  }
  auto table = [&](bool col) {
    int lines = col ? w : h, len = col ? h : w;
    std::vector<int> res(lines * len * len);
    for (int i = 0; i < lines; ++i) {
      for (int l = len - 1; l >= 0; --l) {
        int sum = 0, u = 0;
        for (int v = l; v < len; ++v) {
          if (u >= 0) {
            u = tr[u].ch[letter(col ? a[v][i] : a[i][v])];
            if (u) {
              sum += tr[u].score;
            } else {
              u = -1;
            }
          }
          res[(i * len + l) * len + v] = sum + (l + 1 <= v ? res[(i * len + l + 1) * len + v] : 0);
        }
      }
    }
    return res;
  };
  auto hor = table(false), ver = table(true);
  for (int r = 1; r < h; ++r) {
    for (int k = 0; k < w * w; ++k) {
      hor[r * w * w + k] += hor[(r - 1) * w * w + k];
    }
  }
  WordSubgridRatio out{-1, 1, 0};
  for (int r = 0; r < h; ++r) {
    for (int y = r; y < h; ++y) {
      for (int l = 0; l < w; ++l) {
        std::int64_t down = 0;
        for (int v = l; v < w; ++v) {
          down += ver[(v * h + r) * h + y];
          int z = l * w + v;
          std::int64_t score = down + hor[y * w * w + z] - (r ? hor[(r - 1) * w * w + z] : 0),
                       den = y - r + v - l + 2;
          auto lhs = score * out.denominator, rhs = out.numerator * den;
          if (lhs > rhs) {
            out = {score, den, 1};
          } else if (lhs == rhs) {
            ++out.count;
          }
        }
      }
    }
  }
  auto gcd = std::gcd(out.numerator, out.denominator);
  out.numerator /= gcd;
  out.denominator /= gcd;
  return out;
}
} // namespace eez::daily::board
