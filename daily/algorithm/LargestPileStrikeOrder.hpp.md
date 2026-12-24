---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestPileStrikeOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestPileStrikeOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/LargestPileStrikeOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestPileStrikeOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace largest_pile_elimination_order_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace largest_pile_elimination_order_detail\ninline std::vector<std::size_t>\
    \ largest_pile_elimination_order(std::span<const std::uint32_t> a,\n         \
    \                                                      std::uint32_t k) {\n  \
    \  using namespace largest_pile_elimination_order_detail;\n\n    check(a.size());\n\
    \    if (!k)\n        throw std::invalid_argument(\"zero strike\");\n    std::vector<std::size_t>\
    \ order;\n    for (std::size_t i = 0; i < a.size(); ++i)\n        if (a[i])\n\
    \            order.push_back(i);\n    std::sort(order.begin(), order.end(), [&](auto\
    \ i, auto j) {\n        auto x = (a[i] - 1) % k, y = (a[j] - 1) % k;\n       \
    \ return x != y ? x > y : i < j;\n    });\n    return order;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestPileStrikeOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestPileStrikeOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace largest_pile_elimination_order_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace largest_pile_elimination_order_detail\ninline std::vector<std::size_t>\
    \ largest_pile_elimination_order(std::span<const std::uint32_t> a,\n         \
    \                                                      std::uint32_t k) {\n  \
    \  using namespace largest_pile_elimination_order_detail;\n\n    check(a.size());\n\
    \    if (!k)\n        throw std::invalid_argument(\"zero strike\");\n    std::vector<std::size_t>\
    \ order;\n    for (std::size_t i = 0; i < a.size(); ++i)\n        if (a[i])\n\
    \            order.push_back(i);\n    std::sort(order.begin(), order.end(), [&](auto\
    \ i, auto j) {\n        auto x = (a[i] - 1) % k, y = (a[j] - 1) % k;\n       \
    \ return x != y ? x > y : i < j;\n    });\n    return order;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LargestPileStrikeOrder.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestPileStrikeOrder.hpp
layout: document
title: "\u6700\u5927\u306E\u5C71\u3092\u5B9A\u6570\u305A\u3064\u524A\u3063\u305F\u3068\
  \u304D\u306E\u6D88\u6EC5\u9806"
---

毎手、今もっとも高い正の山から $K$ 個を取り除く（0 で打ち切る）。同じ高さなら元添字が小さい方を選ぶ。 全山の消滅順を求める。

## API

名前空間は `eez::daily`。`largest_pile_elimination_order(heights,k)`。$K>0$ が必要。最初から 0 の山は含めない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/LargestPileStrikeOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(largest_pile_elimination_order(A{7,3,9,0},3)==std::vector<std::size_t>({1,2,0}));
}
~~~

## 正当性と計算量

$K$ より大きい山が残る間は必ずそこが選ばれ、どの山も消えない。全山が $1$ から $K$ に入った時点で、初期高さ $h>0$ の残りは $1+(h-1)\bmod K$。以後は選ぶたびに消滅するため、この残量の降順と元添字の昇順でよい。

山数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
