#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BundleRatioOfferBlocks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BundleRatioOfferBlocks.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BundleRatioBlock {
  int end;
  std::int64_t common;
};
inline std::vector<BundleRatioBlock>
bundle_ratio_offer_blocks(const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<BundleRatioBlock> out;
  std::int64_t lcm = 1, g = 0;
  for (int i = 0; i < static_cast<int>(a.size()); ++i) {
    auto [u, v] = a[i];
    if (u <= 0 || v <= 0) {
      throw std::invalid_argument("positive offers required");
    }
    auto product = std::int64_t(u) * v, ng = std::gcd(g, product),
         factor = v / std::gcd(lcm, std::int64_t(v));
    if (lcm > ng / factor || ng % (lcm * factor) != 0) {
      out.push_back({i, lcm});
      lcm = v;
      g = product;
    } else {
      lcm *= factor;
      g = ng;
    }
  }
  if (!a.empty()) {
    out.push_back({static_cast<int>(a.size()), lcm});
  }
  return out;
}
} // namespace eez::daily
