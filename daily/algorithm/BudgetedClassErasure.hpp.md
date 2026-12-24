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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedClassErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedClassErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/BudgetedClassErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedClassErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nnamespace fewest_remaining_classes_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace fewest_remaining_classes_detail\ninline std::uint64_t fewest_remaining_classes(std::span<const\
    \ std::uint32_t> a,\n                                              std::uint64_t\
    \ budget) {\n    using namespace fewest_remaining_classes_detail;\n\n    check(a.size());\n\
    \    std::map<std::uint32_t, std::size_t> f;\n    for (auto x : a)\n        ++f[x];\n\
    \    U left = f.size();\n    std::vector<std::size_t> sizes;\n    for (auto [x,\
    \ c] : f) {\n        (void)x;\n        sizes.push_back(c);\n    }\n    std::sort(sizes.begin(),\
    \ sizes.end());\n    for (U c : sizes) {\n        if (budget < c)\n          \
    \  break;\n        budget -= c;\n        --left;\n    }\n    return left;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedClassErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedClassErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nnamespace fewest_remaining_classes_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace fewest_remaining_classes_detail\ninline std::uint64_t fewest_remaining_classes(std::span<const\
    \ std::uint32_t> a,\n                                              std::uint64_t\
    \ budget) {\n    using namespace fewest_remaining_classes_detail;\n\n    check(a.size());\n\
    \    std::map<std::uint32_t, std::size_t> f;\n    for (auto x : a)\n        ++f[x];\n\
    \    U left = f.size();\n    std::vector<std::size_t> sizes;\n    for (auto [x,\
    \ c] : f) {\n        (void)x;\n        sizes.push_back(c);\n    }\n    std::sort(sizes.begin(),\
    \ sizes.end());\n    for (U c : sizes) {\n        if (budget < c)\n          \
    \  break;\n        budget -= c;\n        --left;\n    }\n    return left;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetedClassErasure.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetedClassErasure.hpp
layout: document
title: "\u53D6\u308A\u9664\u3051\u308B\u500B\u6570\u306E\u7BC4\u56F2\u3067\u6B8B\u308B\
  \u8272\u6570\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

多重集合から最大 $K$ 個削除できる。 残る異なる値の数の最小値を返す。

## API

名前空間は `eez::daily`。`fewest_remaining_classes(values,budget)`。予算が総数以上なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BudgetedClassErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(fewest_remaining_classes(A{3,3,4,5,5},3)==1);
}
~~~

## 正当性と計算量

一つの色を減らすにはその色の全個体を払う必要があり、一部削除に利益はない。必要額が小さい色から消すのが最適。色ごとの個数を昇順に並べ、予算を超える直前で止める。

要素数 $N$、色数 $D$ として時間 $O(N\log D)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
