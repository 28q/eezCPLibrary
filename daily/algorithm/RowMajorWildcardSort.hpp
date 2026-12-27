// https://28q.github.io/eezCPLibrary/daily/algorithm/RowMajorWildcardSort.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowMajorWildcardSort.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <tuple>
namespace eez::daily::board {
struct RowMajorFillPlan {
  std::vector<int> rows, columns;
  Matrix completed;
};
inline std::optional<RowMajorFillPlan> row_major_wildcard_sort(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (std::int64_t(h) * w + w >= std::numeric_limits<int>::max()) {
    throw std::length_error("ordering graph");
  }
  using Pair = std::pair<int, int>;
  std::vector<std::tuple<int, int, int>> intervals;
  std::vector<std::vector<int>> graph(w);
  std::vector<int> deg(w);
  auto edge = [&](int x, int y) {
    graph[x].push_back(y);
    ++deg[y];
  };
  for (int r = 0; r < h; ++r) {
    std::vector<Pair> v;
    for (int c = 0; c < w; ++c) {
      if (a[r][c] < 0) {
        throw std::invalid_argument("negative");
      }
      if (a[r][c]) {
        v.emplace_back(a[r][c], c);
      }
    }
    std::sort(v.begin(), v.end());
    intervals.emplace_back(v.empty() ? 0 : v.front().first, v.empty() ? 0 : v.back().first, r);
    int prev = -1;
    for (std::size_t j = 0; j < v.size();) {
      std::size_t k = j;
      while (k < v.size() && v[k].first == v[j].first) {
        ++k;
      }
      int next = -1;
      if (k < v.size()) {
        next = graph.size();
        graph.emplace_back();
        deg.push_back(0);
      }
      for (auto l = j; l < k; ++l) {
        if (prev >= 0) {
          edge(prev, v[l].second);
        }
        if (next >= 0) {
          edge(v[l].second, next);
        }
      }
      prev = next;
      j = k;
    }
  }
  std::sort(intervals.begin(), intervals.end());
  RowMajorFillPlan out;
  int last = 0;
  for (auto [lo, hi, r] : intervals) {
    if (lo < last) {
      return std::nullopt;
    }
    last = hi;
    out.rows.push_back(r);
  }
  std::queue<int> q;
  for (std::size_t i = 0; i < deg.size(); ++i) {
    if (!deg[i]) {
      q.push(static_cast<int>(i));
    }
  }
  std::size_t processed = 0;
  while (!q.empty()) {
    int v = q.front();
    q.pop();
    ++processed;
    if (v < w) {
      out.columns.push_back(v);
    }
    for (int u : graph[v]) {
      if (--deg[u] == 0) {
        q.push(u);
      }
    }
  }
  if (processed != graph.size()) {
    return std::nullopt;
  }
  last = 1;
  for (int r : out.rows) {
    out.completed.emplace_back();
    for (int c : out.columns) {
      if (a[r][c]) {
        last = a[r][c];
      }
      out.completed.back().push_back(last);
    }
  }
  return out;
}
} // namespace eez::daily::board
