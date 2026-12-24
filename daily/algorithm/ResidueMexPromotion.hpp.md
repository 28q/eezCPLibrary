---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_05.cpp
    title: tests/sequence_operations_multiset_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueMexPromotion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueMexPromotion.hpp
  bundledCode: "#line 2 \"daily/algorithm/ResidueMexPromotion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueMexPromotion.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_residue_preserving_mex_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_residue_preserving_mex_detail\ninline std::uint64_t\
    \ maximum_residue_preserving_mex(std::span<const std::uint32_t> a,\n         \
    \                                           std::uint32_t h) {\n    using namespace\
    \ maximum_residue_preserving_mex_detail;\n\n    check(a.size());\n    if (!h)\n\
    \        throw std::invalid_argument(\"positive step required\");\n    std::vector<std::uint32_t>\
    \ f(std::min<std::size_t>(a.size(), h));\n    for (auto x : a)\n        if (x\
    \ % h < f.size())\n            ++f[x % h];\n    for (U x = 0; x < a.size(); ++x)\
    \ {\n        auto r = x % h;\n        if (!f[r])\n            return x;\n    \
    \    --f[r];\n    }\n    return a.size();\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueMexPromotion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueMexPromotion.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_residue_preserving_mex_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_residue_preserving_mex_detail\ninline std::uint64_t\
    \ maximum_residue_preserving_mex(std::span<const std::uint32_t> a,\n         \
    \                                           std::uint32_t h) {\n    using namespace\
    \ maximum_residue_preserving_mex_detail;\n\n    check(a.size());\n    if (!h)\n\
    \        throw std::invalid_argument(\"positive step required\");\n    std::vector<std::uint32_t>\
    \ f(std::min<std::size_t>(a.size(), h));\n    for (auto x : a)\n        if (x\
    \ % h < f.size())\n            ++f[x % h];\n    for (U x = 0; x < a.size(); ++x)\
    \ {\n        auto r = x % h;\n        if (!f[r])\n            return x;\n    \
    \    --f[r];\n    }\n    return a.size();\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ResidueMexPromotion.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ResidueMexPromotion.hpp
layout: document
title: "\u56FA\u5B9A\u6B69\u5E45\u306E\u5897\u6E1B\u3067 MEX \u3092\u6700\u5927\u306B\
  \u3059\u308B"
---

非負整数の多重集合に対し、1 個を $h$ 増減できる。値が負になる操作は禁止。 達成可能な MEX の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_residue_preserving_mex(values,h)`。$h=0$ は `invalid_argument`。入力の順序は無関係。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ResidueMexPromotion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_residue_preserving_mex(A{5,2,1,7},3)==0);
}
~~~

## 正当性と計算量

各剰余の個数は不変で、逆に同じ剰余の非負の値へは単調な増減だけで到達できる。0 から順に必要な剰余の 1 個を予約し、足りなくなる最初の整数が最大 MEX。$N$ を超える MEX には少なくとも $N+1$ 個必要なので探索範囲も有限。

要素数 $N$ に対して時間 $O(N)$、追加空間 $O(\min(N,h))$。
