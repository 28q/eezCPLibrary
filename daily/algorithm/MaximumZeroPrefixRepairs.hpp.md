---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_08.cpp
    title: tests/sequence_transforms/range_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumZeroPrefixRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumZeroPrefixRepairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumZeroPrefixRepairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumZeroPrefixRepairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ZeroPrefixRepair{std::size_t count;std::vector<std::int64_t>\
    \ values;};\n// At prescribed mutable positions, assign arbitrary signed integers.\n\
    inline std::optional<ZeroPrefixRepair> maximum_zero_prefix_repairs(std::span<const\
    \ int> p,std::span<const int> can){\n    if(p.size()!=can.size())return std::nullopt;\n\
    \    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    prefix length\");\n    for(int b:can)if(b!=0 && b!=1)return std::nullopt;\n  \
    \  ZeroPrefixRepair out{0,std::vector<std::int64_t>(p.begin(),p.end())};\n   \
    \ std::int64_t running=0;std::size_t i=0;\n    while(i<p.size() && !can[i]){running+=p[i++];out.count+=running==0;}\n\
    \    while(i<p.size()){\n        const auto l=i++;std::map<std::int64_t,std::size_t>\
    \ freq;freq[0]=1;\n        std::int64_t suffix=0,mode=0;std::size_t best=1;\n\
    \        while(i<p.size() && !can[i]){suffix+=p[i++];const auto f=++freq[suffix];if(f>best){best=f;mode=suffix;}}\n\
    \        out.values[l]=-mode-running;running=suffix-mode;out.count+=best;\n  \
    \  }return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumZeroPrefixRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumZeroPrefixRepairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ZeroPrefixRepair{std::size_t count;std::vector<std::int64_t>\
    \ values;};\n// At prescribed mutable positions, assign arbitrary signed integers.\n\
    inline std::optional<ZeroPrefixRepair> maximum_zero_prefix_repairs(std::span<const\
    \ int> p,std::span<const int> can){\n    if(p.size()!=can.size())return std::nullopt;\n\
    \    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    prefix length\");\n    for(int b:can)if(b!=0 && b!=1)return std::nullopt;\n  \
    \  ZeroPrefixRepair out{0,std::vector<std::int64_t>(p.begin(),p.end())};\n   \
    \ std::int64_t running=0;std::size_t i=0;\n    while(i<p.size() && !can[i]){running+=p[i++];out.count+=running==0;}\n\
    \    while(i<p.size()){\n        const auto l=i++;std::map<std::int64_t,std::size_t>\
    \ freq;freq[0]=1;\n        std::int64_t suffix=0,mode=0;std::size_t best=1;\n\
    \        while(i<p.size() && !can[i]){suffix+=p[i++];const auto f=++freq[suffix];if(f>best){best=f;mode=suffix;}}\n\
    \        out.values[l]=-mode-running;running=suffix-mode;out.count+=best;\n  \
    \  }return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximumZeroPrefixRepairs.hpp
  requiredBy:
  - tests/sequence_transforms/range_08.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumZeroPrefixRepairs.hpp
layout: document
title: "\u6307\u5B9A\u70B9\u3092\u66F8\u304D\u63DB\u3048\u3066\u548C 0 \u306E\u63A5\
  \u982D\u8F9E\u3092\u6700\u5927\u5316\u3059\u308B"
---

指定された位置に限って任意整数を代入し、先頭からの和が 0 になる非空接頭辞をできるだけ多くする。 最大個数と書換え済み列。

## API

`eez::daily::maximum_zero_prefix_repairs(p,can)`

can[i]=1 の位置は任意、0 は固定。不正マスク・長さ不一致は std::nullopt。N≤INT_MAX。

**計算量：** 各ブロック内の相異和数の最大を $U$ として $O(N\log(U+2))$ 時間、出力込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumZeroPrefixRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,0,1,-1},can{0,1,0,0};
    auto a=maximum_zero_prefix_repairs(p,can);
    assert(a && a->count==2 && a->values[1]==-2);
}
~~~

## 成立する理由

変更可能位置から次の直前までを一ブロックとする。ブロックの初点の値は以後の全接頭辞和を同じ定数だけずらすため、相対和の最頻値を 0 に合わせれば最適。次の変更点が前ブロックからのずれを打ち消せるので、この選択は独立である。
