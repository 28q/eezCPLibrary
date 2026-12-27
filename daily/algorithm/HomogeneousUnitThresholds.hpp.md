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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HomogeneousUnitThresholds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomogeneousUnitThresholds.hpp
  bundledCode: "#line 2 \"daily/algorithm/HomogeneousUnitThresholds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HomogeneousUnitThresholds.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass HomogeneousUnitThresholds {\n    std::vector<std::uint64_t> best_;\n\
    \n  public:\n    HomogeneousUnitThresholds(unsigned c, std::span<const std::pair<unsigned,\
    \ std::uint64_t>> a) {\n        if (c > 1000000)\n            throw std::length_error(\"\
    budget limit\");\n        std::vector<std::uint64_t> one(c + 1);\n        for\
    \ (auto [p, q] : a) {\n            if (!p || q > 1000000000000ULL)\n         \
    \       throw std::invalid_argument(\"price and quality bounds\");\n         \
    \   if (p <= c)\n                one[p] = std::max(one[p], q);\n        }\n  \
    \      best_.resize(c + 1);\n        for (unsigned p = 1; p <= c; ++p)\n     \
    \       if (one[p])\n                for (unsigned v = p; v <= c; v += p)\n  \
    \                  best_[v] = std::max(best_[v], one[p] * (v / p));\n        for\
    \ (unsigned k = 1; k <= c; ++k)\n            best_[k] = std::max(best_[k], best_[k\
    \ - 1]);\n    }\n    std::optional<unsigned> above(std::uint64_t threshold) const\
    \ {\n        auto it = std::upper_bound(best_.begin(), best_.end(), threshold);\n\
    \        if (it == best_.end())\n            return std::nullopt;\n        return\
    \ static_cast<unsigned>(it - best_.begin());\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomogeneousUnitThresholds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HomogeneousUnitThresholds.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass HomogeneousUnitThresholds {\n    std::vector<std::uint64_t> best_;\n\
    \n  public:\n    HomogeneousUnitThresholds(unsigned c, std::span<const std::pair<unsigned,\
    \ std::uint64_t>> a) {\n        if (c > 1000000)\n            throw std::length_error(\"\
    budget limit\");\n        std::vector<std::uint64_t> one(c + 1);\n        for\
    \ (auto [p, q] : a) {\n            if (!p || q > 1000000000000ULL)\n         \
    \       throw std::invalid_argument(\"price and quality bounds\");\n         \
    \   if (p <= c)\n                one[p] = std::max(one[p], q);\n        }\n  \
    \      best_.resize(c + 1);\n        for (unsigned p = 1; p <= c; ++p)\n     \
    \       if (one[p])\n                for (unsigned v = p; v <= c; v += p)\n  \
    \                  best_[v] = std::max(best_[v], one[p] * (v / p));\n        for\
    \ (unsigned k = 1; k <= c; ++k)\n            best_[k] = std::max(best_[k], best_[k\
    \ - 1]);\n    }\n    std::optional<unsigned> above(std::uint64_t threshold) const\
    \ {\n        auto it = std::upper_bound(best_.begin(), best_.end(), threshold);\n\
    \        if (it == best_.end())\n            return std::nullopt;\n        return\
    \ static_cast<unsigned>(it - best_.begin());\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HomogeneousUnitThresholds.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HomogeneousUnitThresholds.hpp
layout: document
title: "\u4E00\u7A2E\u985E\u3060\u3051\u3092\u8907\u6570\u8CFC\u5165\u3059\u308B\u3068\
  \u304D\u3001\u8907\u6570\u306E\u5FC5\u8981\u6027\u80FD\u3092\u53B3\u5BC6\u306B\u8D85\
  \u3048\u308B\u6700\u5C11\u4E88\u7B97\u3092\u6C42\u3081\u308B"
---

各機種は正の単価と一台の性能を持つ。予算内で選べる機種は一種だけだが、その機種は何台でも買え、性能は加算される。 予算上限まで前処理し、指定性能を厳密に超える最小費用を返す。届かない場合は解なし。

## API

`HomogeneousUnitThresholds(budget,offers).above(goal)`。予算100万以下、単体性能 $10^{12}$ 以下。購入費は正。

~~~cpp
#include "daily/algorithm/HomogeneousUnitThresholds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,std::uint64_t>> a{ {3,8},{5,13} }; HomogeneousUnitThresholds f(10,a); assert(f.above(16)==9);
}
~~~

## 正当性と計算量

同じ単価では性能最大の機種だけを残す。単価の正倍数費用に同型複数個の性能を配り、予算順に累積最大を取る。実現可能性能は単調なので厳密な上界探索で最少予算を返せる。

予算 $C$、機種数 $N$ として前処理時間 $O(N+C\log(C+1))$、空間 $O(C)$。各照会 $O(\log(C+1))$。
