#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EraseValueMaxSubarray.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EraseValueMaxSubarray.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EraseValueSubarrayResult {
  std::int64_t sum;
  std::optional<int> erased;
};
// The remaining sequence and the scored subarray must both be nonempty.
inline std::optional<EraseValueSubarrayResult> erase_value_max_subarray(const std::vector<int> &a) {
  if (a.empty()) {
    return std::nullopt;
  }
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  struct Node {
    bool present = false;
    std::int64_t sum = 0, pref = 0, suff = 0, best = 0;
  };
  const auto join = [](Node x, Node y) {
    if (!x.present) {
      return y;
    }
    if (!y.present) {
      return x;
    }
    return Node{true, x.sum + y.sum, std::max(x.pref, x.sum + y.pref),
                std::max(y.suff, y.sum + x.suff), std::max({x.best, y.best, x.suff + y.pref})};
  };
  const auto leaf = [](int x) { return Node{true, x, x, x, x}; };
  std::size_t base = 1;
  while (base < a.size()) {
    base *= 2;
  }
  std::vector<Node> tr(base * 2);
  std::map<int, std::vector<std::size_t>> pos;
  for (std::size_t i = 0; i < a.size(); ++i) {
    tr[base + i] = leaf(a[i]);
    if (a[i] < 0) {
      pos[a[i]].push_back(i);
    }
  }
  for (std::size_t i = base - 1; i > 0; --i) {
    tr[i] = join(tr[2 * i], tr[2 * i + 1]);
  }
  const auto set = [&](std::size_t i, Node v) {
    i += base;
    tr[i] = v;
    while (i > 1) {
      i /= 2;
      tr[i] = join(tr[2 * i], tr[2 * i + 1]);
    }
  };
  EraseValueSubarrayResult ans{tr[1].best, std::nullopt};
  for (const auto &[value, indices] : pos) {
    for (auto i : indices) {
      set(i, {});
    }
    if (tr[1].present && tr[1].best > ans.sum) {
      ans = {tr[1].best, value};
    }
    for (auto i : indices) {
      set(i, leaf(value));
    }
  }
  return ans;
}
} // namespace eez::daily
