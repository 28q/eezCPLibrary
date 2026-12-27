---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuotientPairRemovalScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotientPairRemovalScore.hpp
  bundledCode: "#line 2 \"daily/algorithm/QuotientPairRemovalScore.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/QuotientPairRemovalScore.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct QuotientRemovalPlan {\n    std::uint64_t score;\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> pairs;\n};\ninline QuotientRemovalPlan quotient_pair_removal_score(std::span<const\
    \ std::uint32_t> a, std::size_t k) {\n    if (a.size() > 1000000 || k > a.size()\
    \ / 2)\n        throw std::invalid_argument(\"pair count\");\n    std::vector<std::pair<unsigned,\
    \ std::size_t>> p;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n       \
    \ if (!a[i])\n            throw std::invalid_argument(\"positive divisor\");\n\
    \        p.emplace_back(a[i], i);\n    }\n    std::sort(p.begin(), p.end());\n\
    \    QuotientRemovalPlan z{0, {}};\n    auto off = a.size() - 2 * k;\n    for\
    \ (std::size_t i = 0; i < off; ++i)\n        z.score += p[i].first;\n    for (std::size_t\
    \ j = 0; j < k; ++j) {\n        auto [u, i] = p[off + j];\n        auto [v, h]\
    \ = p[off + j + k];\n        z.score += u / v;\n        z.pairs.emplace_back(i,\
    \ h);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotientPairRemovalScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/QuotientPairRemovalScore.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct QuotientRemovalPlan {\n    std::uint64_t score;\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> pairs;\n};\ninline QuotientRemovalPlan quotient_pair_removal_score(std::span<const\
    \ std::uint32_t> a, std::size_t k) {\n    if (a.size() > 1000000 || k > a.size()\
    \ / 2)\n        throw std::invalid_argument(\"pair count\");\n    std::vector<std::pair<unsigned,\
    \ std::size_t>> p;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n       \
    \ if (!a[i])\n            throw std::invalid_argument(\"positive divisor\");\n\
    \        p.emplace_back(a[i], i);\n    }\n    std::sort(p.begin(), p.end());\n\
    \    QuotientRemovalPlan z{0, {}};\n    auto off = a.size() - 2 * k;\n    for\
    \ (std::size_t i = 0; i < off; ++i)\n        z.score += p[i].first;\n    for (std::size_t\
    \ j = 0; j < k; ++j) {\n        auto [u, i] = p[off + j];\n        auto [v, h]\
    \ = p[off + j + k];\n        z.score += u / v;\n        z.pairs.emplace_back(i,\
    \ h);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/QuotientPairRemovalScore.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuotientPairRemovalScore.hpp
layout: document
title: "\u3061\u3087\u3046\u3069\u6307\u5B9A\u7D44\u3092\u9664\u7B97\u30DA\u30A2\u306B\
  \u3057\u3066\u3001\u5546\u3068\u6B8B\u3063\u305F\u5024\u306E\u7DCF\u548C\u3092\u6700\
  \u5C0F\u5316\u3059\u308B"
---

正整数の袋から相異なる二要素をちょうど $K$ 回ずつ取り除き、各組で向きを選んで整数商を支払う。残った要素は値をそのまま支払う。 最小総額と分子・分母になる元添字の組を返す。

## API

`quotient_pair_removal_score(values,k)`。各値は32ビット正、件数100万以下、$2K\le N$。

~~~cpp
#include "daily/algorithm/QuotientPairRemovalScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,1,3,7}; assert(quotient_pair_removal_score(a,2).score==0);
}
~~~

## 正当性と計算量

小さい方を分子にすると異値の組は0、等値の組は1。組に使った値より大きい値が余っていれば交換しても、商の増加は高々1で余りの節約がそれ以上。従って最大の $2K$ 個を使える。昇順に前後半を同じ順位で組ませれば、同値が $K$ 回を超える値についてだけ避けられない個数の等値組ができる。

時間 $O(N\log N)$、空間 $O(N)$。
