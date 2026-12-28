// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumRowChoiceOr.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumRowChoiceOr.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct RowChoiceOr {
  std::uint32_t mask;
  std::vector<std::size_t> columns;
};
inline std::optional<RowChoiceOr>
minimum_row_choice_or(const std::vector<std::vector<std::uint32_t>> &a) {
  for (auto &r : a) {
    if (r.empty()) {
      return {};
    }
  }
  std::uint32_t mask = ~std::uint32_t(0);
  for (int bit = 31; bit >= 0; --bit) {
    auto try_mask = mask ^ (std::uint32_t(1) << bit);
    bool ok = true;
    for (auto &r : a) {
      if (std::none_of(r.begin(), r.end(), [&](auto x) { return !(x & ~try_mask); })) {
        ok = false;
        break;
      }
    }
    if (ok) {
      mask = try_mask;
    }
  }
  RowChoiceOr z{mask, {}};
  for (auto &r : a) {
    z.columns.push_back(std::find_if(r.begin(), r.end(), [&](auto x) { return !(x & ~mask); }) -
                        r.begin());
  }
  return z;
}
} // namespace eez::daily::board
