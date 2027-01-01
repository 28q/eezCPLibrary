---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_36.cpp
    title: tests/multiset_expansion_36.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_36_samples.cpp
    title: tests/multiset_expansion_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LossyTwoAccountMaxFloor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LossyTwoAccountMaxFloor.hpp
  bundledCode: "#line 2 \"daily/algorithm/LossyTwoAccountMaxFloor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LossyTwoAccountMaxFloor.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline std::uint32_t lossy_two_account_max_floor(std::span<const\
    \ std::uint32_t> x, std::uint32_t a,\n                                       \
    \          std::uint32_t b) {\n    using U = std::uint64_t;\n    if (x.empty()\
    \ || x.size() > 1000000 || !a || a > b)\n        throw std::invalid_argument(\"\
    accounts or transfer\");\n    U lo = *std::min_element(x.begin(), x.end()), hi\
    \ = *std::max_element(x.begin(), x.end());\n    while (lo < hi) {\n        U mid\
    \ = lo + (hi - lo + 1) / 2, need = 0, give = 0;\n        for (auto v : x)\n  \
    \          if (v < mid)\n                need += (mid - v + a - 1) / a;\n    \
    \        else\n                give += (v - mid) / b;\n        if (need <= give)\n\
    \            lo = mid;\n        else\n            hi = mid - 1;\n    }\n    return\
    \ static_cast<std::uint32_t>(lo);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LossyTwoAccountMaxFloor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LossyTwoAccountMaxFloor.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline std::uint32_t lossy_two_account_max_floor(std::span<const\
    \ std::uint32_t> x, std::uint32_t a,\n                                       \
    \          std::uint32_t b) {\n    using U = std::uint64_t;\n    if (x.empty()\
    \ || x.size() > 1000000 || !a || a > b)\n        throw std::invalid_argument(\"\
    accounts or transfer\");\n    U lo = *std::min_element(x.begin(), x.end()), hi\
    \ = *std::max_element(x.begin(), x.end());\n    while (lo < hi) {\n        U mid\
    \ = lo + (hi - lo + 1) / 2, need = 0, give = 0;\n        for (auto v : x)\n  \
    \          if (v < mid)\n                need += (mid - v + a - 1) / a;\n    \
    \        else\n                give += (v - mid) / b;\n        if (need <= give)\n\
    \            lo = mid;\n        else\n            hi = mid - 1;\n    }\n    return\
    \ static_cast<std::uint32_t>(lo);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LossyTwoAccountMaxFloor.hpp
  requiredBy:
  - tests/multiset_expansion_36_samples.cpp
  - tests/multiset_expansion_36.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LossyTwoAccountMaxFloor.hpp
layout: document
title: "\u4E00\u6210\u5206\u304B\u3089 B \u6E1B\u7B97\u30FB\u4ED6\u6210\u5206\u3078\
  \ A \u52A0\u7B97\u3067\u6700\u5C0F\u5024\u3092\u6700\u5927\u5316"
---

非負の各残高に対し、異なる一口から $B$ 減らし他口を $A$ 増やす。$0<A\le B$。 到達できる最小残高の最大値を返す。

## API

`lossy_two_account_max_floor(balances,a,b)`。非空、100万口以下。入力残高と単位は32ビット。

~~~cpp
#include "daily/algorithm/LossyTwoAccountMaxFloor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,9,6};assert(lossy_two_account_max_floor(a,2,3)==3);
}
~~~

## 正当性と計算量

下限 $t$ に届かない口が必要とする入金回数と、余裕のある口が出せる出金回数を比較する。いったん入出金両方を同じ口へ使っても $A\le B$ なので改善しない。同じ口を経由する二振替は直接振替に置き換えられ、余分な往復は取り除ける。出金可能数が必要数以上なら任意の順に直接に配分できる。

時間 $O(N\log V)$、空間 $O(1)$（$V$ は最大残高が2以上のときその値、それ以下は定数時間/口）。
