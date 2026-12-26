#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActivationBouquetPacking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ActivationBouquetPacking.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ActivationBouquetPlan {
  int day;
  std::vector<int> starts;
};
inline std::optional<ActivationBouquetPlan> activation_bouquet_packing(const std::vector<int> &a,
                                                                       int bouquets, int width) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (bouquets < 0 || width <= 0 || std::any_of(a.begin(), a.end(), [](int x) { return x < 0; })) {
    throw std::invalid_argument("invalid bouquet condition");
  }
  if (!bouquets) {
    return ActivationBouquetPlan{0, {}};
  }
  if (std::int64_t(bouquets) * width > static_cast<std::int64_t>(a.size())) {
    return std::nullopt;
  }
  auto pack = [&](int day, std::vector<int> *out) {
    int streak = 0, got = 0;
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
      streak = (a[i] <= day ? streak + 1 : 0);
      if (streak == width) {
        if (out) {
          out->push_back(i - width + 1);
        }
        streak = 0;
        if (++got == bouquets) {
          return true;
        }
      }
    }
    return false;
  };
  int lo = 0, hi = *std::max_element(a.begin(), a.end());
  while (lo < hi) {
    int m = lo + (hi - lo) / 2;
    if (pack(m, nullptr)) {
      hi = m;
    } else {
      lo = m + 1;
    }
  }
  ActivationBouquetPlan ans{lo, {}};
  pack(lo, &ans.starts);
  return ans;
}
} // namespace eez::daily
