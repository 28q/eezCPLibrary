// https://28q.github.io/eezCPLibrary/daily/algorithm/PerimeterCommandRobot.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PerimeterCommandRobot.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct PerimeterPose {
  int x, y;
  std::string direction;
};
class PerimeterCommandRobot {
  std::int64_t w, h, per, pos = 0;
  bool moved = false;

public:
  PerimeterCommandRobot(int width, int height)
      : w(std::int64_t(width) - 1), h(std::int64_t(height) - 1), per(2 * (w + h)) {
    if (w < 1 || h < 1) {
      throw std::invalid_argument("robot board");
    }
  }
  void step(std::uint64_t k) {
    if (k) {
      moved = true;
    }
    pos = (pos + std::int64_t(k % per)) % per;
  }
  PerimeterPose pose() const {
    if (!pos) {
      return {0, 0, moved ? "South" : "East"};
    }
    if (pos <= w) {
      return {int(pos), 0, "East"};
    }
    if (pos <= w + h) {
      return {int(w), int(pos - w), "North"};
    }
    if (pos <= 2 * w + h) {
      return {int(2 * w + h - pos), int(h), "West"};
    }
    return {0, int(per - pos), "South"};
  }
};
} // namespace eez::daily::board
