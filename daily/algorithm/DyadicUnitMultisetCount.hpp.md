---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_29.cpp
    title: tests/multiset_expansion_29.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_29_samples.cpp
    title: tests/multiset_expansion_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicUnitMultisetCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicUnitMultisetCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/DyadicUnitMultisetCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicUnitMultisetCount.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t dyadic_unit_multiset_count(unsigned n, unsigned k, std::uint32_t\
    \ mod = 998244353) {\n    if (!mod || n > 3000)\n        throw std::out_of_range(\"\
    dyadic partition domain\");\n    if (k > n)\n        return 0;\n    std::vector<std::uint32_t>\
    \ prev(n + 1), cur(n + 1);\n    prev[0] = 1 % mod;\n    for (unsigned i = 1; i\
    \ <= n; ++i) {\n        cur[0] = 0;\n        for (unsigned j = i; j; --j)\n  \
    \          cur[j] = static_cast<std::uint32_t>((std::uint64_t(prev[j - 1]) + (j\
    \ <= i / 2 ? cur[2 * j] : 0)) %\n                                            \
    \    mod);\n        prev.swap(cur);\n    }\n    return prev[k];\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicUnitMultisetCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicUnitMultisetCount.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t dyadic_unit_multiset_count(unsigned n, unsigned k, std::uint32_t\
    \ mod = 998244353) {\n    if (!mod || n > 3000)\n        throw std::out_of_range(\"\
    dyadic partition domain\");\n    if (k > n)\n        return 0;\n    std::vector<std::uint32_t>\
    \ prev(n + 1), cur(n + 1);\n    prev[0] = 1 % mod;\n    for (unsigned i = 1; i\
    \ <= n; ++i) {\n        cur[0] = 0;\n        for (unsigned j = i; j; --j)\n  \
    \          cur[j] = static_cast<std::uint32_t>((std::uint64_t(prev[j - 1]) + (j\
    \ <= i / 2 ? cur[2 * j] : 0)) %\n                                            \
    \    mod);\n        prev.swap(cur);\n    }\n    return prev[k];\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DyadicUnitMultisetCount.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DyadicUnitMultisetCount.hpp
layout: document
title: "\u4E8C\u306E\u975E\u8CA0\u51AA\u306E\u9006\u6570\u3092\u3061\u3087\u3046\u3069\
  \u6307\u5B9A\u500B\u6570\u8DB3\u3057\u3066\u6574\u6570\u306B\u306A\u308B\u591A\u91CD\
  \u96C6\u5408\u3092\u6570\u3048\u308B"
---

各要素が $1,1/2,1/4,\ldots$ のいずれかである多重集合を考える。個数 $N$ と目標の整数和 $K$ が与えられる。 条件を満たす異なる多重集合の個数を指定した法で返す。

## API

`dyadic_unit_multiset_count(n,k,mod=998244353)`。$N$ は3000以下、$K$ は非負32ビット、法は正、合成数可。

~~~cpp
#include "daily/algorithm/DyadicUnitMultisetCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(dyadic_unit_multiset_count(4,2)==2);
}
~~~

## 正当性と計算量

1を含むなら一つ取り去ると $(N-1,K-1)$。含まないなら全要素を倍にして $(N,2K)$ の任意の解との全単射がある。$K>N$ なら0なので、同一の $N$ では $K$ の降順に更新すればよい。空多重集合が和0を作る唯一の解。

時間 $O(N^2)$、空間 $O(N)$。
