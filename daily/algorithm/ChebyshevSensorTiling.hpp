// https://28q.github.io/eezCPLibrary/daily/algorithm/ChebyshevSensorTiling.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChebyshevSensorTiling.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class ChebyshevSensorTiling {
  int h, w, k;
  std::int64_t span;

public:
  ChebyshevSensorTiling(int height, int width, int radius)
      : h(height), w(width), k(radius), span(2LL * radius + 1) {
    if (h < 0 || w < 0 || k < 0) {
      throw std::invalid_argument("dimensions");
    }
  }
  int rows() const { return int((h + span - 1) / span); }
  int cols() const { return int((w + span - 1) / span); }
  std::int64_t count() const { return std::int64_t(rows()) * cols(); }
  Cell center(int i, int j) const {
    if (i < 0 || i >= rows() || j < 0 || j >= cols()) {
      throw std::out_of_range("sensor");
    }
    return {int(std::min<std::int64_t>(h - 1, i * span + k)),
            int(std::min<std::int64_t>(w - 1, j * span + k))};
  }
};
} // namespace eez::daily::board
