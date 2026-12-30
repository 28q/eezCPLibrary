---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_03.cpp
    title: tests/sequence_transforms/range_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSupportedGrowth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSupportedGrowth.hpp
  bundledCode: "#line 2 \"daily/algorithm/NeighborSupportedGrowth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSupportedGrowth.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// Increment i iff it has an immediate neighbor j with A[j]>=A[i] at that\
    \ time.\ninline std::optional<std::int64_t> neighbor_supported_growth(\n     \
    \   std::span<const int> p,std::span<const int> q){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::int64_t moves=0;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        if(q[i]<p[i])return std::nullopt;\n        if(q[i]==p[i])continue;\n\
    \        const auto floor=std::int64_t(q[i])-1;\n        if((!i || q[i-1]<floor)\
    \ && (i+1==p.size() || q[i+1]<floor))return std::nullopt;\n        moves+=std::int64_t(q[i])-p[i];\n\
    \    }\n    return moves;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSupportedGrowth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSupportedGrowth.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n// Increment i iff it has an immediate neighbor j with A[j]>=A[i] at that\
    \ time.\ninline std::optional<std::int64_t> neighbor_supported_growth(\n     \
    \   std::span<const int> p,std::span<const int> q){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::int64_t moves=0;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        if(q[i]<p[i])return std::nullopt;\n        if(q[i]==p[i])continue;\n\
    \        const auto floor=std::int64_t(q[i])-1;\n        if((!i || q[i-1]<floor)\
    \ && (i+1==p.size() || q[i+1]<floor))return std::nullopt;\n        moves+=std::int64_t(q[i])-p[i];\n\
    \    }\n    return moves;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NeighborSupportedGrowth.hpp
  requiredBy:
  - tests/sequence_transforms/range_03.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborSupportedGrowth.hpp
layout: document
title: "\u96A3\u63A5\u3059\u308B\u5024\u304C\u81EA\u8EAB\u4EE5\u4E0A\u306E\u4F4D\u7F6E\
  \u3060\u3051\u306B1\u3092\u52A0\u7B97\u3059\u308B\u5217\u5909\u63DB"
---

現在値以上の高さの隣がある位置だけを 1 増やし、指定した高さ列へ成長させる。 到達可能なら強制される最小手数。

## API

`eez::daily::neighbor_supported_growth(p,q)`

左右どちらの直近の隣でもよい。長さ違い・減少の要求・支持不足は `std::nullopt`。孤立した一点は変化できない。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborSupportedGrowth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0}, q{2,3,2};
    assert(neighbor_supported_growth(p,q)==7);
    assert(!neighbor_supported_growth(p,std::vector<int>{0,3,0}));
}
~~~

## 成立する理由

増やす位置 $i$ には、最後の一手の直前に $Q_i-1$ 以上の隣が必要。高さは減らないので、目標列の隣にその高さがないなら不可能。逆にすべての増加を「到着する高さ」の小さい順に実行する。高さ $h$ を作るとき、指定した隣は、もとから高いか、または既に $h-1$ 以上まで成長しており支持できる。手数は各不足量の和。
