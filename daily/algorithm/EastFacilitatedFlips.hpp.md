---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_01.cpp
    title: tests/sequence_transforms/range_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EastFacilitatedFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EastFacilitatedFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/EastFacilitatedFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EastFacilitatedFlips.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <vector>\n\n\
    namespace eez::daily {\n// Flip bit i>0 only while bit i-1 is 1. Position 0 is\
    \ fixed.\ninline std::optional<std::vector<std::size_t>> east_facilitated_flips(\n\
    \        std::span<const int> p, std::span<const int> q) {\n    if (p.size()!=q.size())\
    \ return std::nullopt;\n    std::vector<bool> bridge(p.size());\n    bool needs_support=false;\n\
    \    for (std::size_t i=p.size();i--;) {\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1)) return std::nullopt;\n        bridge[i]=needs_support && !p[i]\
    \ && !q[i];\n        needs_support=(p[i]!=q[i]) || bridge[i];\n    }\n    if (needs_support)\
    \ return std::nullopt;\n    std::vector<std::size_t> moves;\n    for (std::size_t\
    \ i=1;i<p.size();++i)\n        if ((!p[i] && q[i]) || bridge[i]) moves.push_back(i);\n\
    \    for (std::size_t i=p.size();i--;)\n        if ((p[i] && !q[i]) || bridge[i])\
    \ moves.push_back(i);\n    return moves;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EastFacilitatedFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EastFacilitatedFlips.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <vector>\n\n\
    namespace eez::daily {\n// Flip bit i>0 only while bit i-1 is 1. Position 0 is\
    \ fixed.\ninline std::optional<std::vector<std::size_t>> east_facilitated_flips(\n\
    \        std::span<const int> p, std::span<const int> q) {\n    if (p.size()!=q.size())\
    \ return std::nullopt;\n    std::vector<bool> bridge(p.size());\n    bool needs_support=false;\n\
    \    for (std::size_t i=p.size();i--;) {\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1)) return std::nullopt;\n        bridge[i]=needs_support && !p[i]\
    \ && !q[i];\n        needs_support=(p[i]!=q[i]) || bridge[i];\n    }\n    if (needs_support)\
    \ return std::nullopt;\n    std::vector<std::size_t> moves;\n    for (std::size_t\
    \ i=1;i<p.size();++i)\n        if ((!p[i] && q[i]) || bridge[i]) moves.push_back(i);\n\
    \    for (std::size_t i=p.size();i--;)\n        if ((p[i] && !q[i]) || bridge[i])\
    \ moves.push_back(i);\n    return moves;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EastFacilitatedFlips.hpp
  requiredBy:
  - tests/sequence_transforms/range_01.cpp
  timestamp: '2026-12-25 01:47:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EastFacilitatedFlips.hpp
layout: document
title: "\u5DE6\u304C 1 \u306E\u4F4D\u7F6E\u3060\u3051\u70B9\u53CD\u8EE2\u3059\u308B"
---

二値列 $P,Q$ に対し、左隣が $1$ のときだけその位置を反転して一致させる最短手順を求める。

## API

`eez::daily::east_facilitated_flips(p,q)`

返り値は実際にこの順で押せる位置列。長さ違い・非二値・到達不能は `std::nullopt`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/EastFacilitatedFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,0}, q{1,0,1};
    assert((east_facilitated_flips(p,q)==std::vector<std::size_t>{1,2,1}));
}
~~~

## 成立する理由

右から、直右を反転するために一度でも自分が 1 にならねばならないかを追う。元も目標も 0 なら、一時的な 0→1→0 が必要な場合だけ二手を計上する。元と目標の異なる位置には少なくとも一手が必要。すべての 0→1 を左から、次に 1→0 を右から実行すれば各下界が同時に達成できる。先頭を変える必要が生じたときだけ不可能。
