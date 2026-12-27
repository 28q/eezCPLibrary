// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedThreeArrayPairProducts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedThreeArrayPairProducts.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct RankedPairProductsTriple {
  std::uint64_t value;
  std::array<int, 3> index;
};
inline std::optional<RankedPairProductsTriple>
ranked_three_array_pair_products(const std::vector<int> &a, const std::vector<int> &b,
                                 const std::vector<int> &c, std::uint64_t k) {
  using U = std::uint64_t;
  using P = std::pair<int, int>;
  std::array<std::vector<P>, 3> v;
  std::array<const std::vector<int> *, 3> src{&a, &b, &c};
  U count = 1;
  for (int t = 0; t < 3; ++t) {
    if (src[t]->size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    for (int i = 0; i < int(src[t]->size()); ++i) {
      int x = (*src[t])[i];
      if (x < 0) {
        throw std::invalid_argument("negative value");
      }
      v[t].emplace_back(x, i);
    }
    std::sort(v[t].rbegin(), v[t].rend());
    U n = v[t].size();
    count = (n && count > std::numeric_limits<U>::max() / n) ? std::numeric_limits<U>::max()
                                                             : count * n;
  }
  if (!k || k > count) {
    return std::nullopt;
  }
  using T = std::tuple<U, int, int, int>;
  std::priority_queue<T> heap;
  auto add = [&](int i, int j, int l) {
    U x = v[0][i].first, y = v[1][j].first, z = v[2][l].first;
    heap.emplace(x * y + y * z + z * x, i, j, l);
  };
  add(0, 0, 0);
  while (true) {
    auto [s, i, j, l] = heap.top();
    heap.pop();
    if (--k == 0) {
      return RankedPairProductsTriple{s, {v[0][i].second, v[1][j].second, v[2][l].second}};
    }
    if (j == 0 && l == 0 && i + 1 < int(v[0].size())) {
      add(i + 1, 0, 0);
    }
    if (l == 0 && j + 1 < int(v[1].size())) {
      add(i, j + 1, 0);
    }
    if (l + 1 < int(v[2].size())) {
      add(i, j, l + 1);
    }
  }
}
} // namespace eez::daily
