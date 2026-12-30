---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_03.cpp
    title: tests/sequence_operations_multiset_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ArrayCloneEqualization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrayCloneEqualization.hpp
  bundledCode: "#line 2 \"daily/algorithm/ArrayCloneEqualization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrayCloneEqualization.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace clone_and_swap_equalization_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace clone_and_swap_equalization_detail\ninline std::uint64_t clone_and_swap_equalization(std::span<const\
    \ std::uint32_t> a) {\n    using namespace clone_and_swap_equalization_detail;\n\
    \n    check(a.size());\n    if (a.empty())\n        return 0;\n    std::map<std::uint32_t,\
    \ U> f;\n    U top = 0;\n    for (auto x : a)\n        top = std::max(top, ++f[x]);\n\
    \    U moves = a.size() - top;\n    while (top < a.size()) {\n        top *= 2;\n\
    \        ++moves;\n    }\n    return moves;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrayCloneEqualization.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ArrayCloneEqualization.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace clone_and_swap_equalization_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace clone_and_swap_equalization_detail\ninline std::uint64_t clone_and_swap_equalization(std::span<const\
    \ std::uint32_t> a) {\n    using namespace clone_and_swap_equalization_detail;\n\
    \n    check(a.size());\n    if (a.empty())\n        return 0;\n    std::map<std::uint32_t,\
    \ U> f;\n    U top = 0;\n    for (auto x : a)\n        top = std::max(top, ++f[x]);\n\
    \    U moves = a.size() - top;\n    while (top < a.size()) {\n        top *= 2;\n\
    \        ++moves;\n    }\n    return moves;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ArrayCloneEqualization.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ArrayCloneEqualization.hpp
layout: document
title: "\u5168\u591A\u91CD\u96C6\u5408\u306E\u8907\u88FD\u3068\u8981\u7D20\u4EA4\u63DB\
  \u306B\u3088\u308B\u5168\u5024\u4E00\u81F4"
---

袋の複製に 1 手、任意の 2 袋間で品を 1 個ずつ交換するのに 1 手かかる。初めに袋は 1 個。 いずれかの袋を一色にする最小手数を求める。

## API

名前空間は `eez::daily`。`clone_and_swap_equalization(values)`。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ArrayCloneEqualization.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(clone_and_swap_equalization(A{1,1,2,3,4})==5);
}
~~~

## 正当性と計算量

目標色が初めに $f$ 個であれば、複製 1 回で全体のその色の所持数は高々 2 倍。最終袋の複製元をさかのぼる鎖では、目標色を増やす 1 手につき最大 1 個で、交換も少なくとも $N-f$ 回必要。最も目標色の多い袋を複製してそこから必要なだけ交換すれば、1 段階ごとに在庫を最大 2 倍まで詰められ、両下界を達成する。最頻色を選べばよい。

袋の初期要素数 $N$、色数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
