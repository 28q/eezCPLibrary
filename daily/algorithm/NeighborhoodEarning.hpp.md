---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_04.cpp
    title: tests/sequence_operations_multiset_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborhoodEarning.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborhoodEarning.hpp
  bundledCode: "#line 2 \"daily/algorithm/NeighborhoodEarning.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborhoodEarning.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nnamespace maximum_neighborhood_earnings_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_neighborhood_earnings_detail\ninline std::uint64_t maximum_neighborhood_earnings(std::span<const\
    \ std::uint32_t> a,\n                                                   std::uint32_t\
    \ radius) {\n    using namespace maximum_neighborhood_earnings_detail;\n\n   \
    \ check(a.size());\n    std::map<U, U> f;\n    for (U x : a)\n        f[x] +=\
    \ x;\n    std::vector<U> key, best{0};\n    std::size_t j = 0;\n    for (auto\
    \ [x, w] : f) {\n        while (j < key.size() && x - key[j] > radius)\n     \
    \       ++j;\n        best.push_back(std::max(best.back(), best[j] + w));\n  \
    \      key.push_back(x);\n    }\n    return best.back();\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborhoodEarning.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborhoodEarning.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nnamespace maximum_neighborhood_earnings_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_neighborhood_earnings_detail\ninline std::uint64_t maximum_neighborhood_earnings(std::span<const\
    \ std::uint32_t> a,\n                                                   std::uint32_t\
    \ radius) {\n    using namespace maximum_neighborhood_earnings_detail;\n\n   \
    \ check(a.size());\n    std::map<U, U> f;\n    for (U x : a)\n        f[x] +=\
    \ x;\n    std::vector<U> key, best{0};\n    std::size_t j = 0;\n    for (auto\
    \ [x, w] : f) {\n        while (j < key.size() && x - key[j] > radius)\n     \
    \       ++j;\n        best.push_back(std::max(best.back(), best[j] + w));\n  \
    \      key.push_back(x);\n    }\n    return best.back();\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NeighborhoodEarning.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborhoodEarning.hpp
layout: document
title: "\u9078\u3093\u3060\u5024\u306E\u8FD1\u508D\u3092\u5168\u524A\u9664\u3059\u308B\
  \u591A\u91CD\u96C6\u5408\u306E\u6700\u5927\u5F97\u70B9"
---

整数の個体を一つ選ぶとその値 $x$ の点を得て、他値 $y$ で $0<|y-x|\le R$ の全個体を消す。選んだ個体も消える。 獲得点の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_neighborhood_earnings(values,radius)`。同値の他の個体は消えない。値 0 は使用してよい。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/NeighborhoodEarning.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_neighborhood_earnings(A{2,2,3,3,3,4},1)==9);
}
~~~

## 正当性と計算量

同じ値の個体は一つ採用できればすべて採用して損はない。したがって値ごとの重みを $x$ と頻度の積とした、距離 $R$ 以下の頂点対を同時に選べない問題。整列した値の右端 $j$ を飛ばすか、採用して距離が $R$ より大きい最後の接頭区間の最適値を足すかの 2 択である。

要素数 $N$、値の種類 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
