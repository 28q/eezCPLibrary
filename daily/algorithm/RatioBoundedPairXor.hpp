// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RatioBoundedPairXor.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RatioBoundedPairXor.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RatioXorPair {
  std::uint32_t value;
  int first, second;
};
inline std::optional<RatioXorPair> ratio_bounded_pair_xor(const std::vector<std::uint32_t> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty()) {
    return std::nullopt;
  }
  int n = int(a.size());
  std::vector<std::pair<std::uint32_t, int>> seq;
  for (int i = 0; i < n; ++i) {
    seq.emplace_back(a[i], i);
  }
  std::sort(seq.begin(), seq.end());
  struct Node {
    std::array<std::size_t, 2> ch{};
    int cnt = 0, idx = -1;
  };
  std::vector<Node> trie(1);
  auto update = [&](std::uint32_t x, int i, int delta) {
    std::size_t u = 0;
    for (int b = 31; b >= 0; --b) {
      unsigned v = (x >> b) & 1u;
      if (!trie[u].ch[v]) {
        trie[u].ch[v] = trie.size();
        trie.emplace_back();
      }
      u = trie[u].ch[v];
      trie[u].cnt += delta;
    }
    if (delta > 0) {
      trie[u].idx = i;
    }
  };
  int l = 0;
  RatioXorPair ans{0, 0, 0};
  for (int j = 0; j < n; ++j) {
    auto [x, id] = seq[j];
    update(x, id, 1);
    while (std::uint64_t(seq[l].first) * 2 < x) {
      update(seq[l].first, seq[l].second, -1);
      ++l;
    }
    std::size_t u = 0;
    for (int b = 31; b >= 0; --b) {
      unsigned v = (x >> b) & 1u;
      auto t = trie[u].ch[v ^ 1];
      u = (t && trie[t].cnt) ? t : trie[u].ch[v];
    }
    int other = trie[u].idx;
    if ((x ^ a[other]) > ans.value) {
      ans = {x ^ a[other], id, other};
    }
  }
  return ans;
}
} // namespace eez::daily
