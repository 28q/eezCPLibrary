---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_02.cpp
    title: tests/sequence_operations_multiset_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedValueSpread.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedValueSpread.hpp
  bundledCode: "#line 2 \"daily/algorithm/BudgetedValueSpread.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedValueSpread.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_unit_edit_spread_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_unit_edit_spread_detail\n\ninline std::uint64_t minimum_unit_edit_spread(std::span<const\
    \ std::uint32_t> p,\n                                              std::uint64_t\
    \ budget) {\n    using namespace minimum_unit_edit_spread_detail;\n    check(p.size());\n\
    \    if (p.empty())\n        return 0;\n    std::vector<std::uint32_t> a(p.begin(),\
    \ p.end());\n    std::sort(a.begin(), a.end());\n    std::size_t i = 0, j = a.size()\
    \ - 1;\n    while (i < j) {\n        U w = a[j] - a[i];\n        if (!w)\n   \
    \         return 0;\n        if (i + 1 <= a.size() - j) {\n            U c = i\
    \ + 1, g = a[i + 1] - a[i];\n            if (g > budget / c)\n               \
    \ return w - budget / c;\n            budget -= g * c;\n            ++i;\n   \
    \     } else {\n            U c = a.size() - j, g = a[j] - a[j - 1];\n       \
    \     if (g > budget / c)\n                return w - budget / c;\n          \
    \  budget -= g * c;\n            --j;\n        }\n    }\n    return 0;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedValueSpread.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedValueSpread.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_unit_edit_spread_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_unit_edit_spread_detail\n\ninline std::uint64_t minimum_unit_edit_spread(std::span<const\
    \ std::uint32_t> p,\n                                              std::uint64_t\
    \ budget) {\n    using namespace minimum_unit_edit_spread_detail;\n    check(p.size());\n\
    \    if (p.empty())\n        return 0;\n    std::vector<std::uint32_t> a(p.begin(),\
    \ p.end());\n    std::sort(a.begin(), a.end());\n    std::size_t i = 0, j = a.size()\
    \ - 1;\n    while (i < j) {\n        U w = a[j] - a[i];\n        if (!w)\n   \
    \         return 0;\n        if (i + 1 <= a.size() - j) {\n            U c = i\
    \ + 1, g = a[i + 1] - a[i];\n            if (g > budget / c)\n               \
    \ return w - budget / c;\n            budget -= g * c;\n            ++i;\n   \
    \     } else {\n            U c = a.size() - j, g = a[j] - a[j - 1];\n       \
    \     if (g > budget / c)\n                return w - budget / c;\n          \
    \  budget -= g * c;\n            --j;\n        }\n    }\n    return 0;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetedValueSpread.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetedValueSpread.hpp
layout: document
title: "\u5358\u4F4D\u5897\u6E1B\u3067\u6700\u5927\u3068\u6700\u5C0F\u306E\u5DEE\u3092\
  \u7E2E\u3081\u308B"
---

非負整数の多重集合に対して、合計 $B$ 手以内で任意の要素を 1 ずつ増減する。 最大値と最小値の差の最小値を求める。

## API

名前空間は `eez::daily`。`minimum_unit_edit_spread(values,budget)`。空または 1 要素なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BudgetedValueSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_unit_edit_spread(A{1,1,9},5)==3);
}
~~~

## 正当性と計算量

幅を 1 減らすには、最小側を一段上げるか最大側を一段下げる必要がある。両端それぞれで段を進める限界費用は、その高さまで加わった要素数であり非減少。二つの非減少な費用列を安い順に取り出すのが最適で、次の元の高さまでまとめられる。両端が出会ったら終了。

要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
