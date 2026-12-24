---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_04.cpp
    title: tests/sequence_transforms/range_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleJumpBinaryTraffic.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleJumpBinaryTraffic.hpp
  bundledCode: "#line 2 \"daily/algorithm/DoubleJumpBinaryTraffic.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleJumpBinaryTraffic.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct DoubleJumpRun{std::size_t zero_rank;std::size_t jumps;};\n// Directed\
    \ triple rewrite 110 -> 011 (not the reverse).\ninline std::optional<std::vector<DoubleJumpRun>>\
    \ double_jump_binary_traffic(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(n!=q.size())return std::nullopt;\n  \
    \  std::vector<std::size_t> a,b;\n    for(std::size_t i=0;i<n;++i){\n        if((p[i]!=0\
    \ && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;\n        if(!p[i])a.push_back(i);\n\
    \        if(!q[i])b.push_back(i);\n    }\n    if(a.size()!=b.size())return std::nullopt;\n\
    \    std::vector<DoubleJumpRun> out;\n    for(std::size_t j=0;j<a.size();++j){\n\
    \        if(a[j]<b[j] || (a[j]-b[j])%2)return std::nullopt;\n        if(a[j]!=b[j])out.push_back({j,(a[j]-b[j])/2});\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleJumpBinaryTraffic.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleJumpBinaryTraffic.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct DoubleJumpRun{std::size_t zero_rank;std::size_t jumps;};\n// Directed\
    \ triple rewrite 110 -> 011 (not the reverse).\ninline std::optional<std::vector<DoubleJumpRun>>\
    \ double_jump_binary_traffic(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(n!=q.size())return std::nullopt;\n  \
    \  std::vector<std::size_t> a,b;\n    for(std::size_t i=0;i<n;++i){\n        if((p[i]!=0\
    \ && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;\n        if(!p[i])a.push_back(i);\n\
    \        if(!q[i])b.push_back(i);\n    }\n    if(a.size()!=b.size())return std::nullopt;\n\
    \    std::vector<DoubleJumpRun> out;\n    for(std::size_t j=0;j<a.size();++j){\n\
    \        if(a[j]<b[j] || (a[j]-b[j])%2)return std::nullopt;\n        if(a[j]!=b[j])out.push_back({j,(a[j]-b[j])/2});\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DoubleJumpBinaryTraffic.hpp
  requiredBy:
  - tests/sequence_transforms/range_04.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoubleJumpBinaryTraffic.hpp
layout: document
title: "110 \u3092 011 \u306B\u7F6E\u304D\u63DB\u3048\u308B\u4E8C\u6B69\u79FB\u52D5"
---

二値列で連続する 110 を 011 に書き換え、目標列へ到達する手順を求める。 0 の順番ごとの連続ジャンプ数。総数は最小。

## API

`eez::daily::double_jump_binary_traffic(p,q)`

逆方向の書き換えは不可。zero_rank は左から 0 始まり。同じ 0 を jumps 回連続で二歩左へ動かす。長さ違い・非二値・不能は `std::nullopt`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/DoubleJumpBinaryTraffic.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,1,1,0},q{0,1,1,1,1};
    auto a=double_jump_binary_traffic(p,q);
    assert(a && a->front().jumps==2);
}
~~~

## 成立する理由

0 は他の 0 を追い越せず、一手でちょうど二歩左へ移る。したがって順番ごとに初期位置が目標位置以上で差は偶数であることが必要。左の 0 から順に目標へ動かすと、進路上の他の 0 はすでに目的地の外にあり、未処理の 0 は右側なので、この条件で十分。
