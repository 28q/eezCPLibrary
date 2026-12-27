---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_26.cpp
    title: tests/multiset_expansion_26.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_26_samples.cpp
    title: tests/multiset_expansion_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BugBudgetLineAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BugBudgetLineAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/BugBudgetLineAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BugBudgetLineAllocation.hpp.html\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint32_t bug_budget_line_allocation(std::span<const\
    \ unsigned> bugs, unsigned lines, unsigned cap,\n                            \
    \                    std::uint32_t mod) {\n    if (!mod || bugs.size() > 500 ||\
    \ lines > 500 || cap > 500)\n        throw std::invalid_argument(\"line allocation\
    \ limits\");\n    std::vector<std::vector<std::uint32_t>> d(lines + 1, std::vector<std::uint32_t>(cap\
    \ + 1));\n    d[0][0] = 1 % mod;\n    for (auto b : bugs)\n        if (b <= cap)\n\
    \            for (unsigned l = 1; l <= lines; ++l)\n                for (unsigned\
    \ s = b; s <= cap; ++s)\n                    d[l][s] = static_cast<std::uint32_t>((std::uint64_t(d[l][s])\
    \ + d[l - 1][s - b]) % mod);\n    std::uint64_t z = 0;\n    for (auto v : d[lines])\n\
    \        z += v;\n    return static_cast<std::uint32_t>(z % mod);\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BugBudgetLineAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BugBudgetLineAllocation.hpp.html\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint32_t bug_budget_line_allocation(std::span<const\
    \ unsigned> bugs, unsigned lines, unsigned cap,\n                            \
    \                    std::uint32_t mod) {\n    if (!mod || bugs.size() > 500 ||\
    \ lines > 500 || cap > 500)\n        throw std::invalid_argument(\"line allocation\
    \ limits\");\n    std::vector<std::vector<std::uint32_t>> d(lines + 1, std::vector<std::uint32_t>(cap\
    \ + 1));\n    d[0][0] = 1 % mod;\n    for (auto b : bugs)\n        if (b <= cap)\n\
    \            for (unsigned l = 1; l <= lines; ++l)\n                for (unsigned\
    \ s = b; s <= cap; ++s)\n                    d[l][s] = static_cast<std::uint32_t>((std::uint64_t(d[l][s])\
    \ + d[l - 1][s - b]) % mod);\n    std::uint64_t z = 0;\n    for (auto v : d[lines])\n\
    \        z += v;\n    return static_cast<std::uint32_t>(z % mod);\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BugBudgetLineAllocation.hpp
  requiredBy:
  - tests/multiset_expansion_26_samples.cpp
  - tests/multiset_expansion_26.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BugBudgetLineAllocation.hpp
layout: document
title: "\u3061\u3087\u3046\u3069\u6307\u5B9A\u884C\u6570\u3092\u62C5\u5F53\u8005\u306B\
  \u914D\u308A\u3001\u8AA4\u308A\u7DCF\u6570\u304C\u4E0A\u9650\u5185\u3068\u306A\u308B\
  \u914D\u5206\u6570\u3092\u6C42\u3081\u308B"
---

担当者 $i$ が書く一行には必ず $a_i$ 個の誤りがある。担当者ごとの非負の行数を選び、総行数を指定値に合わせる。 誤りが上限以下となる異なる担当行数ベクトルの個数を指定法で返す。行の並び順は区別しない。

## API

`bug_budget_line_allocation(bugs,lines,cap,mod)`。担当者・行数・上限は各500以下、法は正32ビット。誤り0の担当者も許す。

~~~cpp
#include "daily/algorithm/BugBudgetLineAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{1,1,1}; assert(bug_budget_line_allocation(a,3,3,100)==10);
}
~~~

## 正当性と計算量

担当者を一人ずつ加え、行数・正確な誤り数を添字にしたDPを更新。行数を昇順にすれば、新担当者を既に用いた状態へもう一行足せる。こうして同じ行数ベクトルを順列として重ねて数えない。

担当者数 $N$、行数 $L$、誤り上限 $B$ として時間 $O(NL(B+1)+B)$、空間 $O((L+1)(B+1))$。
