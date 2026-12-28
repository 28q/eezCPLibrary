---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_32.cpp
    title: tests/multiset_expansion_32.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_32_samples.cpp
    title: tests/multiset_expansion_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RandomOrderCapacityPrefix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomOrderCapacityPrefix.hpp
  bundledCode: "#line 2 \"daily/algorithm/RandomOrderCapacityPrefix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RandomOrderCapacityPrefix.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <numeric>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CapacityPrefixDistribution\
    \ {\n    std::vector<long double> tail;\n    long double mean;\n};\ninline CapacityPrefixDistribution\
    \ random_order_capacity_prefix(std::span<const std::uint32_t> weights,\n     \
    \                                                          unsigned cap) {\n \
    \   using U = std::uint64_t;\n    auto n = weights.size();\n    if (n > 60 ||\
    \ cap > 5000)\n        throw std::length_error(\"capacity profile\");\n    std::vector<std::vector<U>>\
    \ d(n + 1, std::vector<U>(cap + 1));\n    std::vector<U> bin(n + 1);\n    d[0][0]\
    \ = bin[0] = 1;\n    std::size_t seen = 0;\n    for (auto w : weights) {\n   \
    \     ++seen;\n        for (auto k = seen; k > 0; --k) {\n            bin[k] +=\
    \ bin[k - 1];\n            if (w <= cap)\n                for (unsigned s = w;\
    \ s <= cap; ++s)\n                    d[k][s] += d[k - 1][s - w];\n        }\n\
    \    }\n    CapacityPrefixDistribution z{{1}, 0};\n    for (std::size_t k = 1;\
    \ k <= n; ++k) {\n        auto count = std::accumulate(d[k].begin(), d[k].end(),\
    \ U{});\n        z.tail.push_back(static_cast<long double>(count) / bin[k]);\n\
    \        z.mean += z.tail.back();\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomOrderCapacityPrefix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RandomOrderCapacityPrefix.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <numeric>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CapacityPrefixDistribution\
    \ {\n    std::vector<long double> tail;\n    long double mean;\n};\ninline CapacityPrefixDistribution\
    \ random_order_capacity_prefix(std::span<const std::uint32_t> weights,\n     \
    \                                                          unsigned cap) {\n \
    \   using U = std::uint64_t;\n    auto n = weights.size();\n    if (n > 60 ||\
    \ cap > 5000)\n        throw std::length_error(\"capacity profile\");\n    std::vector<std::vector<U>>\
    \ d(n + 1, std::vector<U>(cap + 1));\n    std::vector<U> bin(n + 1);\n    d[0][0]\
    \ = bin[0] = 1;\n    std::size_t seen = 0;\n    for (auto w : weights) {\n   \
    \     ++seen;\n        for (auto k = seen; k > 0; --k) {\n            bin[k] +=\
    \ bin[k - 1];\n            if (w <= cap)\n                for (unsigned s = w;\
    \ s <= cap; ++s)\n                    d[k][s] += d[k - 1][s - w];\n        }\n\
    \    }\n    CapacityPrefixDistribution z{{1}, 0};\n    for (std::size_t k = 1;\
    \ k <= n; ++k) {\n        auto count = std::accumulate(d[k].begin(), d[k].end(),\
    \ U{});\n        z.tail.push_back(static_cast<long double>(count) / bin[k]);\n\
    \        z.mean += z.tail.back();\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RandomOrderCapacityPrefix.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RandomOrderCapacityPrefix.hpp
layout: document
title: "\u7121\u4F5C\u70BA\u306A\u5230\u7740\u9806\u3067\u3001\u521D\u3081\u3066\u5BB9\
  \u91CF\u3092\u8D85\u3048\u308B\u307E\u3067\u306B\u53D7\u3051\u5165\u308C\u308B\u500B\
  \u6570\u5206\u5E03\u3092\u6C42\u3081\u308B"
---

非負の個別使用量を持つ客を一様な無作為順で受け入れる。次の客が残り容量に収まらなければ、その時点で打ち切る。 少なくとも各人数を受け入れられる確率と人数の期待値を返す。

## API

`random_order_capacity_prefix(weights,cap)`。人数60以下、容量5000以下。tail[0]=1。

~~~cpp
#include "daily/algorithm/RandomOrderCapacityPrefix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{0,3};auto z=random_order_capacity_prefix(a,0);assert(z.mean==0.5L && z.tail[2]==0);
}
~~~

## 正当性と計算量

先頭の $k$ 人の集合は全てのサイズ $k$ の部分集合で一様。非負なので先頭 $k$ 人全てを受け入れる条件はその合計が容量以下であることと同値。個数と使用量で部分集合を数え、全体の組合せ数で割る。期待値は裾確率の和。

人数 $N$、容量 $C$ に対して時間 $O(N^2(C+1))$、空間 $O(N(C+1))$。整数で数え上げ、確率の除算のみlong doubleを使う。
