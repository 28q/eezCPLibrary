---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_18.cpp
    title: tests/multiset_expansion_18.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_18_samples.cpp
    title: tests/multiset_expansion_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicDialConsensus.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicDialConsensus.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicDialConsensus.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicDialConsensus.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct DialConsensus\
    \ {\n    std::uint64_t steps;\n    std::uint32_t position;\n};\ninline DialConsensus\
    \ cyclic_dial_consensus(std::uint32_t m, std::vector<std::uint32_t> a) {\n   \
    \ if (!m || m > 1000000000 || a.size() > 1000000)\n        throw std::out_of_range(\"\
    dial sizes\");\n    for (auto x : a)\n        if (x >= m)\n            throw std::out_of_range(\"\
    dial position\");\n    if (a.empty())\n        return {0, 0};\n    using U = std::uint64_t;\n\
    \    std::sort(a.begin(), a.end());\n    std::size_t n = a.size();\n    a.reserve(2\
    \ * n);\n    for (std::size_t i = 0; i < n; ++i)\n        a.push_back(a[i] + m);\n\
    \    std::vector<U> ps(a.size() + 1);\n    for (std::size_t i = 0; i < a.size();\
    \ ++i)\n        ps[i + 1] = ps[i] + a[i];\n    DialConsensus best{std::numeric_limits<U>::max(),\
    \ 0};\n    std::size_t j = 0;\n    for (std::size_t i = 0; i < n; ++i) {\n   \
    \     while (j < i + n && a[j] - a[i] <= m / 2)\n            ++j;\n        U v\
    \ = ps[j] - ps[i] - U(j - i) * a[i] + U(i + n - j) * (a[i] + m) - (ps[i + n] -\
    \ ps[j]);\n        if (v < best.steps)\n            best = {v, a[i]};\n    }\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicDialConsensus.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicDialConsensus.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct DialConsensus\
    \ {\n    std::uint64_t steps;\n    std::uint32_t position;\n};\ninline DialConsensus\
    \ cyclic_dial_consensus(std::uint32_t m, std::vector<std::uint32_t> a) {\n   \
    \ if (!m || m > 1000000000 || a.size() > 1000000)\n        throw std::out_of_range(\"\
    dial sizes\");\n    for (auto x : a)\n        if (x >= m)\n            throw std::out_of_range(\"\
    dial position\");\n    if (a.empty())\n        return {0, 0};\n    using U = std::uint64_t;\n\
    \    std::sort(a.begin(), a.end());\n    std::size_t n = a.size();\n    a.reserve(2\
    \ * n);\n    for (std::size_t i = 0; i < n; ++i)\n        a.push_back(a[i] + m);\n\
    \    std::vector<U> ps(a.size() + 1);\n    for (std::size_t i = 0; i < a.size();\
    \ ++i)\n        ps[i + 1] = ps[i] + a[i];\n    DialConsensus best{std::numeric_limits<U>::max(),\
    \ 0};\n    std::size_t j = 0;\n    for (std::size_t i = 0; i < n; ++i) {\n   \
    \     while (j < i + n && a[j] - a[i] <= m / 2)\n            ++j;\n        U v\
    \ = ps[j] - ps[i] - U(j - i) * a[i] + U(i + n - j) * (a[i] + m) - (ps[i + n] -\
    \ ps[j]);\n        if (v < best.steps)\n            best = {v, a[i]};\n    }\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CyclicDialConsensus.hpp
  requiredBy:
  - tests/multiset_expansion_18.cpp
  - tests/multiset_expansion_18_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicDialConsensus.hpp
layout: document
title: "\u74B0\u72B6\u76EE\u76DB\u306E\u5168\u30C0\u30A4\u30E4\u30EB\u3092\u4E00\u3064\
  \u306E\u76EE\u76DB\u306B\u305D\u308D\u3048\u308B\u6700\u5C11\u30B9\u30C6\u30C3\u30D7\
  \u6570\u3092\u6C42\u3081\u308B"
---

各ダイヤルは $0$ から $M-1$ の整数を円周順に並べている。一手で任意のダイヤル一個を左右いずれかに一目盛進める。 全ダイヤルをそろえる最少ステップ数と実現する目盛を返す。

## API

`cyclic_dial_consensus(modulus,positions)`。$1\le M\le 10^9$、個数100万以下。空入力では目盛0、費用0。

~~~cpp
#include "daily/algorithm/CyclicDialConsensus.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=cyclic_dial_consensus(10,{0,1,9}); assert(z.steps==2 && z.position==0);
}
~~~

## 正当性と計算量

目盛を連続な円周に拡張すると、各距離の傾きが増すのは入力位置、減るのはその対蹠点だけ。入力点間では距離和は凹で、端点の少なくとも一方が最小候補になる。円周の列を二周並べ、各入力位置から半周以内を順方向、残りを逆方向に取り、座標の累積和で合計する。

個数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
