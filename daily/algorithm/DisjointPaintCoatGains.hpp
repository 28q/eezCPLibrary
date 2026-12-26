// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPaintCoatGains.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointPaintCoatGains.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct PaintCoatRect {
  int top, left, bottom, right;
};
struct PaintCoatPlan {
  int exact_cells;
  std::vector<PaintCoatRect> rectangles;
};
inline PaintCoatPlan disjoint_paint_coat_gains(const Matrix &a, int k) {
  auto [h, w] = detail::shape(a);
  if (!h || !w || k < 0) {
    throw std::invalid_argument("shape or layers");
  }
  int baseline = 0;
  Matrix gain(h, std::vector<std::int32_t>(w));
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      int x = a[i][j];
      if (x < 0) {
        throw std::invalid_argument("paint");
      }
      baseline += x == k;
      gain[i][j] = (x == k - 1) - (x == k);
    }
  }
  PaintCoatPlan out{baseline, {}};
  struct Candidate {
    int gain = 0;
    PaintCoatRect box{};
  };
  for (int axis = 0; axis < 2; ++axis) {
    int n = axis ? w : h, m = axis ? h : w;
    std::vector<Candidate> left(n + 1), right(n + 1);
    for (int first = 0; first < n; ++first) {
      std::vector<int> column(m);
      for (int last = first; last < n; ++last) {
        int begin = 0, sum = 0;
        Candidate best;
        for (int j = 0; j < m; ++j) {
          column[j] += axis ? gain[j][last] : gain[last][j];
          sum += column[j];
          if (sum > best.gain) {
            best = {sum, axis ? PaintCoatRect{begin, first, j + 1, last + 1}
                              : PaintCoatRect{first, begin, last + 1, j + 1}};
          }
          if (sum <= 0) {
            sum = 0;
            begin = j + 1;
          }
        }
        if (best.gain > left[last + 1].gain) {
          left[last + 1] = best;
        }
        if (best.gain > right[first].gain) {
          right[first] = best;
        }
      }
    }
    for (int i = 1; i <= n; ++i) {
      if (left[i - 1].gain > left[i].gain) {
        left[i] = left[i - 1];
      }
    }
    for (int i = n - 1; i >= 0; --i) {
      if (right[i + 1].gain > right[i].gain) {
        right[i] = right[i + 1];
      }
    }
    for (int j = 0; j <= n; ++j) {
      int total = baseline + left[j].gain + right[j].gain;
      if (total > out.exact_cells) {
        out.exact_cells = total;
        out.rectangles.clear();
        if (left[j].gain) {
          out.rectangles.push_back(left[j].box);
        }
        if (right[j].gain) {
          out.rectangles.push_back(right[j].box);
        }
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
