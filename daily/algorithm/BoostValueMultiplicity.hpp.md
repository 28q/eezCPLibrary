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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoostValueMultiplicity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoostValueMultiplicity.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoostValueMultiplicity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoostValueMultiplicity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace largest_increment_multiplicity_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace largest_increment_multiplicity_detail\n\ninline std::uint64_t\
    \ largest_increment_multiplicity(std::span<const std::uint32_t> p,\n         \
    \                                           std::uint64_t budget) {\n    using\
    \ namespace largest_increment_multiplicity_detail;\n    check(p.size());\n   \
    \ std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    U acc = 0, best = 0;\n    std::size_t left = 0;\n    for (std::size_t\
    \ j = 0; j < a.size(); ++j) {\n        acc += a[j];\n        while (U(a[j]) *\
    \ (j - left + 1) - acc > budget)\n            acc -= a[left++];\n        best\
    \ = std::max<U>(best, j - left + 1);\n    }\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoostValueMultiplicity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoostValueMultiplicity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace largest_increment_multiplicity_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace largest_increment_multiplicity_detail\n\ninline std::uint64_t\
    \ largest_increment_multiplicity(std::span<const std::uint32_t> p,\n         \
    \                                           std::uint64_t budget) {\n    using\
    \ namespace largest_increment_multiplicity_detail;\n    check(p.size());\n   \
    \ std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    U acc = 0, best = 0;\n    std::size_t left = 0;\n    for (std::size_t\
    \ j = 0; j < a.size(); ++j) {\n        acc += a[j];\n        while (U(a[j]) *\
    \ (j - left + 1) - acc > budget)\n            acc -= a[left++];\n        best\
    \ = std::max<U>(best, j - left + 1);\n    }\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoostValueMultiplicity.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoostValueMultiplicity.hpp
layout: document
title: "\u52A0\u7B97\u306E\u4E88\u7B97\u5185\u3067\u4E00\u3064\u306E\u5024\u306E\u983B\
  \u5EA6\u3092\u6700\u5927\u5316\u3059\u308B"
---

各手で任意の 1 要素を 1 増やせる。手数の上限 $B$ の下で、同じ整数をできるだけ多く集める。 達成可能な最大出現数を返す。

## API

名前空間は `eez::daily`。`largest_increment_multiplicity(values,budget)`。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BoostValueMultiplicity.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(largest_increment_multiplicity(A{1,2,4},5)==3);
}
~~~

## 正当性と計算量

固定した目標値には、それ以下の近い値から順に合わせるのが最安。採用した値の最大まで目標を下げても損しないので、整列列の連続窓のみ調べればよい。窓の右端を上げると必要額が単調増加し、左端を進めると減少する。

要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
