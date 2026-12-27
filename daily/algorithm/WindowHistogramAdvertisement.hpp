// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowHistogramAdvertisement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WindowHistogramAdvertisement.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> window_histogram_advertisement(const std::vector<int> &a,
                                                                int width) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (width <= 0) {
    throw std::invalid_argument("nonpositive width");
  }
  for (int h : a) {
    if (h < 0) {
      throw std::invalid_argument("negative height");
    }
  }
  int n = (int)a.size();
  if (width > n) {
    return {};
  }
  using I = std::int64_t;
  int wins = n - width + 1;
  std::vector<int> lo(n), hi(n), st;
  for (int i = 0; i < n; ++i) {
    while (!st.empty() && a[st.back()] >= a[i]) {
      st.pop_back();
    }
    lo[i] = st.empty() ? 0 : st.back() + 1;
    st.push_back(i);
  }
  st.clear();
  for (int i = n - 1; i >= 0; --i) {
    while (!st.empty() && a[st.back()] >= a[i]) {
      st.pop_back();
    }
    hi[i] = st.empty() ? n : st.back();
    st.push_back(i);
  }
  struct Line {
    I m = 0, b = 0;
    I at(int x) const { return m * x + b; }
  };
  if (static_cast<std::size_t>(wins) > std::vector<Line>().max_size() / 4) {
    throw std::length_error("too many windows");
  }
  std::vector<Line> tree(static_cast<std::size_t>(wins) * 4);
  auto line = [&](auto &&self, std::size_t v, int l, int r, Line f) -> void {
    int m = l + (r - l) / 2;
    if (f.at(m) > tree[v].at(m)) {
      std::swap(f, tree[v]);
    }
    if (r - l == 1) {
      return;
    }
    if (f.at(l) > tree[v].at(l)) {
      self(self, 2 * v, l, m, f);
    } else if (f.at(r - 1) > tree[v].at(r - 1)) {
      self(self, 2 * v + 1, m, r, f);
    }
  };
  auto add = [&](auto &&self, std::size_t v, int l, int r, int ql, int qr, Line f) -> void {
    if (qr <= l || r <= ql || ql >= qr) {
      return;
    }
    if (ql <= l && r <= qr) {
      line(line, v, l, r, f);
      return;
    }
    int m = l + (r - l) / 2;
    self(self, 2 * v, l, m, ql, qr, f);
    self(self, 2 * v + 1, m, r, ql, qr, f);
  };
  for (int i = 0; i < n; ++i) {
    int L = lo[i], R = hi[i], u = std::min(L, R - width), w = std::max(L, R - width);
    I h = a[i];
    add(add, 1, 0, wins, L - width + 1, u, {h, h * (width - L)});
    add(add, 1, 0, wins, u, w + 1, {0, h * std::min(width, R - L)});
    add(add, 1, 0, wins, w + 1, R, {-h, h * R});
  }
  std::vector<I> out(wins);
  for (int x = 0; x < wins; ++x) {
    int l = 0, r = wins;
    std::size_t v = 1;
    for (;;) {
      out[x] = std::max(out[x], tree[v].at(x));
      if (r - l == 1) {
        break;
      }
      int m = l + (r - l) / 2;
      if (x < m) {
        r = m;
        v *= 2;
      } else {
        l = m;
        v = 2 * v + 1;
      }
    }
  }
  return out;
}
} // namespace eez::daily
