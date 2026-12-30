---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_02.cpp
    title: tests/sequence_transforms/range_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedParallelIncrements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedParallelIncrements.hpp
  bundledCode: "#line 2 \"daily/algorithm/SeparatedParallelIncrements.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedParallelIncrements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SeparatedIncrementAnswer {\n    std::int64_t\
    \ rounds;\n    // Position i increments in 'length' consecutive round IDs modulo\
    \ rounds.\n    struct Arc{std::int64_t begin,length;};\n    std::vector<Arc> per_index;\n\
    };\n// In a round, increment a subset of indices by one, pairwise separation >=\
    \ gap.\ninline std::optional<SeparatedIncrementAnswer> separated_parallel_increments(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t gap){\n   \
    \ if(p.size()!=q.size() || !gap)return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::int64_t active=0,m=0;\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        const auto d=std::int64_t(q[i])-p[i];if(d<0)return\
    \ std::nullopt;\n        if(i>=gap)active-=std::int64_t(q[i-gap])-p[i-gap];\n\
    \        active+=d;m=std::max(m,active);\n    }\n    SeparatedIncrementAnswer\
    \ out{m,{}};std::int64_t start=0;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        const auto d=std::int64_t(q[i])-p[i];out.per_index.push_back({start,d});\n\
    \        if(m)start=d>=m-start?d-(m-start):start+d;\n    }\n    return out;\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedParallelIncrements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedParallelIncrements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SeparatedIncrementAnswer {\n    std::int64_t\
    \ rounds;\n    // Position i increments in 'length' consecutive round IDs modulo\
    \ rounds.\n    struct Arc{std::int64_t begin,length;};\n    std::vector<Arc> per_index;\n\
    };\n// In a round, increment a subset of indices by one, pairwise separation >=\
    \ gap.\ninline std::optional<SeparatedIncrementAnswer> separated_parallel_increments(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t gap){\n   \
    \ if(p.size()!=q.size() || !gap)return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::int64_t active=0,m=0;\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        const auto d=std::int64_t(q[i])-p[i];if(d<0)return\
    \ std::nullopt;\n        if(i>=gap)active-=std::int64_t(q[i-gap])-p[i-gap];\n\
    \        active+=d;m=std::max(m,active);\n    }\n    SeparatedIncrementAnswer\
    \ out{m,{}};std::int64_t start=0;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        const auto d=std::int64_t(q[i])-p[i];out.per_index.push_back({start,d});\n\
    \        if(m)start=d>=m-start?d-(m-start):start+d;\n    }\n    return out;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SeparatedParallelIncrements.hpp
  requiredBy:
  - tests/sequence_transforms/range_02.cpp
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeparatedParallelIncrements.hpp
layout: document
title: "\u9078\u629E\u6DFB\u5B57\u9593\u306E\u8DDD\u96E2\u304C K \u4EE5\u4E0A\u306E\
  \u540C\u6642\u5358\u4F4D\u52A0\u7B97\u306E\u6700\u5C0F\u56DE\u6570"
---

各操作で互いの添字差が K 以上となる位置を選び、その全位置に1を加算する。元列を目標列にする最小操作回数を求める。 最少ラウンド数と位置別の巡回区間。

## API

`eez::daily::separated_parallel_increments(p,q,gap)`

gap は正。長さ違い・減少を要する場合は `std::nullopt`。一致時 rounds=0。位置 i の加算ラウンドは begin から length 個、rounds で巡回する。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間、構成出力に $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SeparatedParallelIncrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4), q{1,3,2,1};
    auto a=separated_parallel_increments(p,q,2);
    assert(a && a->rounds==5);
}
~~~

## 成立する理由

幅 $K$ の窓の中の任意の二点は同じラウンドに選べないため、窓内の不足量合計の最大値 $M$ が下界。$K>N$ なら全列を窓とする。全不足を位置順に連結して $0,1,\ldots,M-1$ のラウンドを順に巡回割当する。どの窓でも連続して高々 $M$ 個を使うので同じラウンドは重ならず、下界に達する。
