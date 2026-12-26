// https://28q.github.io/eezCPLibrary/daily/algorithm/ScoredMarginCells.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoredMarginCells.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/MinCostFlow.hpp"
namespace eez::daily::board {
struct ScoredMargins {
  std::int64_t score;
  Bits chosen;
};
inline std::optional<ScoredMargins> scored_margin_cells(const Matrix &a, const Bits &allowed,
                                                        const std::vector<int> &rows,
                                                        const std::vector<int> &cols) {
  auto dims = detail::shape(a);
  auto [h, w] = dims;
  if (!h || !w || dims != detail::bits(allowed) || rows.size() != static_cast<std::size_t>(h) ||
      cols.size() != static_cast<std::size_t>(w) ||
      std::int64_t(h) + w + 2 > std::numeric_limits<int>::max()) {
    throw std::invalid_argument("shape");
  }
  std::int64_t sr = 0, sc = 0;
  for (int k : rows) {
    if (k < 0) {
      throw std::invalid_argument("negative quota");
    }
    sr += k;
  }
  for (int k : cols) {
    if (k < 0) {
      throw std::invalid_argument("negative quota");
    }
    sc += k;
  }
  if (sr != sc || sr > h * w) {
    return std::nullopt;
  }
  int source = h + w, sink = source + 1;
  eez::daily::MinCostFlow flow(sink + 1);
  for (int i = 0; i < h; ++i) {
    flow.add_edge(source, i, rows[i], 0);
  }
  for (int j = 0; j < w; ++j) {
    flow.add_edge(h + j, sink, cols[j], 0);
  }
  auto top = a[0][0];
  for (auto &row : a) {
    for (auto v : row) {
      top = std::max(top, v);
    }
  }
  std::vector<std::pair<int, std::size_t>> edges;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (allowed[i][j] == '1') {
        edges.push_back({i * w + j, flow.add_edge(i, h + j, 1, std::int64_t(top) - a[i][j])});
      }
    }
  }
  if (flow.flow(source, sink, sr).flow != sr) {
    return std::nullopt;
  }
  ScoredMargins out{0, Bits(h, std::string(w, '0'))};
  for (auto [v, e] : edges) {
    if (flow.edge(e).flow) {
      out.chosen[v / w][v % w] = '1';
      out.score += a[v / w][v % w];
    }
  }
  return out;
}
} // namespace eez::daily::board
