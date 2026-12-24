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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointMexAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointMexAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/DisjointMexAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointMexAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_group_mex_sum_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_group_mex_sum_detail\n\ninline std::uint64_t maximum_group_mex_sum(std::span<const\
    \ std::uint32_t> p, std::uint32_t k) {\n    using namespace maximum_group_mex_sum_detail;\n\
    \    check(p.size());\n    std::vector<std::uint32_t> f(p.size());\n    for (auto\
    \ x : p)\n        if (x < p.size())\n            ++f[x];\n    U ans = 0, on =\
    \ k;\n    for (auto c : f) {\n        on = std::min<U>(on, c);\n        ans +=\
    \ on;\n        if (!on)\n            break;\n    }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointMexAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointMexAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_group_mex_sum_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_group_mex_sum_detail\n\ninline std::uint64_t maximum_group_mex_sum(std::span<const\
    \ std::uint32_t> p, std::uint32_t k) {\n    using namespace maximum_group_mex_sum_detail;\n\
    \    check(p.size());\n    std::vector<std::uint32_t> f(p.size());\n    for (auto\
    \ x : p)\n        if (x < p.size())\n            ++f[x];\n    U ans = 0, on =\
    \ k;\n    for (auto c : f) {\n        on = std::min<U>(on, c);\n        ans +=\
    \ on;\n        if (!on)\n            break;\n    }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisjointMexAllocation.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointMexAllocation.hpp
layout: document
title: "\u8907\u6570\u306E\u888B\u306B\u5206\u914D\u3057\u3066 MEX \u306E\u7DCF\u548C\
  \u3092\u6700\u5927\u306B\u3059\u308B"
---

非負整数を自由に $K$ 袋へ分配する。各袋の最小の欠けた非負整数を MEX とする。 MEX の総和の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_group_mex_sum(values,k)`。空袋・余りを許し、$K=0$ なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DisjointMexAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_group_mex_sum(A{0,0,1,2,2},2)==4);
}
~~~

## 正当性と計算量

MEX が $j+1$ 以上の袋は $0$ から $j$ を各 1 個持つ。個数の上限は $K$ とその全範囲の頻度の最小値。各整数のコピーを常に先頭から順に袋に入れると、これらの上限を同時に達成できる。各しきい値での袋数を足すことで MEX 総和になる。

要素数 $N$ に対して時間・追加空間とも $O(N)$。
