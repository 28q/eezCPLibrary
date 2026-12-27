// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumSignedSubarrayMinProduct.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumSignedSubarrayMinProduct.hpp.html
#pragma once
#include "../data-structure/SegmentTree.hpp"
#include "SubarrayExtremaProfile.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SignedSubarrayMinProduct {
  std::uint64_t product;
  int l, r;
};
inline std::optional<SignedSubarrayMinProduct>
maximum_signed_subarray_min_product(const std::vector<int> &a) {
  using I = std::int64_t;
  using U = std::uint64_t;
  using P = std::pair<I, int>;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty()) {
    return std::nullopt;
  }
  int n = int(a.size());
  SubarrayExtremaProfile<int> owner(a);
  std::vector<P> p(n + 1);
  for (int j = 0; j < n; ++j) {
    p[j + 1] = {p[j].first + a[j], j + 1};
  }
  auto lo = [](P a, P b) { return std::min(a, b); };
  auto hi = [](P a, P b) { return a.first == b.first ? std::min(a, b) : std::max(a, b); };
  SegmentTree<P, decltype(lo)> mn(p, {std::numeric_limits<I>::max(), n + 1}, lo);
  SegmentTree<P, decltype(hi)> mx(p, {std::numeric_limits<I>::min(), n + 1}, hi);
  std::optional<SignedSubarrayMinProduct> best;
  for (int i = 0; i < n; ++i) {
    auto s = owner.span(i);
    P l, r;
    if (a[i] == 0) {
      l = p[s.left];
      r = p[i + 1];
    } else if (a[i] > 0) {
      l = mn.fold(s.left, i + 1);
      r = mx.fold(i + 1, s.right + 1);
    } else {
      l = mx.fold(s.left, i + 1);
      r = mn.fold(i + 1, s.right + 1);
    }
    I v = a[i], sum = r.first - l.first;
    U x = U(v < 0 ? -v : v), y = U(sum < 0 ? -sum : sum);
    if (x && y > std::numeric_limits<U>::max() / x) {
      throw std::overflow_error("product exceeds uint64");
    }
    U prod = x * y;
    if (!best || prod > best->product ||
        (prod == best->product && std::pair{l.second, r.second} < std::pair{best->l, best->r})) {
      best = SignedSubarrayMinProduct{prod, l.second, r.second};
    }
  }
  return best;
}
} // namespace eez::daily
