// https://28q.github.io/eezCPLibrary/daily/algorithm/FallingBlockLayerTimes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingBlockLayerTimes.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<std::optional<std::int64_t>>
falling_block_layer_times(int w, const std::vector<std::pair<int, std::int64_t>> &blocks) {
  if (w <= 0) {
    throw std::invalid_argument("columns");
  }
  using E = std::pair<std::int64_t, std::size_t>;
  std::vector<std::vector<E>> by(w);
  for (std::size_t i = 0; i < blocks.size(); ++i) {
    auto [c, y] = blocks[i];
    if (c < 0 || c >= w || y < 1) {
      throw std::invalid_argument("block");
    }
    by[c].push_back({y, i});
  }
  std::size_t layers = blocks.size();
  for (auto &col : by) {
    std::sort(col.begin(), col.end());
    for (std::size_t j = 1; j < col.size(); ++j) {
      if (col[j - 1].first == col[j].first) {
        throw std::invalid_argument("occupied");
      }
    }
    layers = std::min(layers, col.size());
  }
  std::vector<std::optional<std::int64_t>> out(blocks.size());
  for (std::size_t j = 0; j < layers; ++j) {
    std::int64_t time = 0;
    for (auto const &col : by) {
      time = std::max(time, col[j].first);
    }
    for (auto const &col : by) {
      out[col[j].second] = time;
    }
  }
  return out;
}
} // namespace eez::daily::board
