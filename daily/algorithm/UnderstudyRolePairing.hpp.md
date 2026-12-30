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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnderstudyRolePairing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnderstudyRolePairing.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnderstudyRolePairing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnderstudyRolePairing.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct UnderstudyPairing {\n    long double probability\
    \ = 1, log_probability = 0;\n    std::vector<std::pair<std::size_t, std::size_t>>\
    \ pairs;\n};\ninline UnderstudyPairing understudy_role_pairing(std::span<const\
    \ long double> p) {\n    if (p.size() % 2)\n        throw std::invalid_argument(\"\
    even performer count\");\n    for (auto x : p)\n        if (!(x >= 0 && x <= 1))\n\
    \            throw std::invalid_argument(\"absence in [0,1]\");\n    std::vector<std::size_t>\
    \ ix(p.size());\n    std::iota(ix.begin(), ix.end(), std::size_t(0));\n    std::sort(ix.begin(),\
    \ ix.end(), [&](auto i, auto j) { return p[i] < p[j]; });\n    UnderstudyPairing\
    \ z;\n    for (std::size_t i = 0; i < p.size() / 2; ++i) {\n        auto a = ix[i],\
    \ b = ix[p.size() - 1 - i];\n        z.pairs.emplace_back(a, b);\n        z.log_probability\
    \ += std::log1p(-p[a] * p[b]);\n    }\n    z.probability = std::exp(z.log_probability);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnderstudyRolePairing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnderstudyRolePairing.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct UnderstudyPairing {\n    long double probability\
    \ = 1, log_probability = 0;\n    std::vector<std::pair<std::size_t, std::size_t>>\
    \ pairs;\n};\ninline UnderstudyPairing understudy_role_pairing(std::span<const\
    \ long double> p) {\n    if (p.size() % 2)\n        throw std::invalid_argument(\"\
    even performer count\");\n    for (auto x : p)\n        if (!(x >= 0 && x <= 1))\n\
    \            throw std::invalid_argument(\"absence in [0,1]\");\n    std::vector<std::size_t>\
    \ ix(p.size());\n    std::iota(ix.begin(), ix.end(), std::size_t(0));\n    std::sort(ix.begin(),\
    \ ix.end(), [&](auto i, auto j) { return p[i] < p[j]; });\n    UnderstudyPairing\
    \ z;\n    for (std::size_t i = 0; i < p.size() / 2; ++i) {\n        auto a = ix[i],\
    \ b = ix[p.size() - 1 - i];\n        z.pairs.emplace_back(a, b);\n        z.log_probability\
    \ += std::log1p(-p[a] * p[b]);\n    }\n    z.probability = std::exp(z.log_probability);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnderstudyRolePairing.hpp
  requiredBy:
  - tests/multiset_expansion_18.cpp
  - tests/multiset_expansion_18_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnderstudyRolePairing.hpp
layout: document
title: "\u72EC\u7ACB\u6545\u969C\u78BA\u7387\u4ED8\u304D\u30DA\u30A2\u5206\u5272\u3067\
  \u5168\u30DA\u30A2\u306B\u751F\u5B58\u8981\u7D20\u304C\u3042\u308B\u78BA\u7387\u3092\
  \u6700\u5927\u5316"
---

偶数人が独立に指定確率で欠席する。全員を二人一組にして、すべての組で少なくとも一人が出席したときに公演が成立する。 最大成立確率、その自然対数、最適ペアの元添字を返す。

## API

`understudy_role_pairing(absence)`。欠席確率は有限の $[0,1]$、人数は偶数。確率が極小のときは `log_probability` を使う。空集合は成立確率1。

~~~cpp
#include "daily/algorithm/UnderstudyRolePairing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<long double> a{0,0,1,1}; auto z=understudy_role_pairing(a); assert(z.probability==1 && z.pairs.size()==2);
}
~~~

## 正当性と計算量

欠席確率 $a\le b\le c\le d$ を取る。両端を組ませた $(1-ad)(1-bc)$ は $(1-ab)(1-cd)$ より $(c-a)(d-b)$、$(1-ac)(1-bd)$ より $(b-a)(d-c)$ だけ大きい。最小と最大を同じ組にする交換を繰り返してよい。

人数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
