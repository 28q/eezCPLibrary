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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingComponentFloodPaint.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingComponentFloodPaint.hpp
  bundledCode: "#line 2 \"daily/algorithm/GrowingComponentFloodPaint.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingComponentFloodPaint.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct GrowingFloodAnswer{std::size_t seed;std::vector<int>\
    \ colors;};\n// Choose a seed once. Recolor its ENTIRE current maximal monochromatic\
    \ run.\ninline GrowingFloodAnswer growing_component_flood_paint(\n        std::span<const\
    \ int> p,int final_color,std::size_t run_limit=1500){\n    if(p.empty())return\
    \ {0,{}};\n    std::vector<int> c;std::vector<std::size_t> first;\n    for(std::size_t\
    \ i=0;i<p.size();++i)if(!i || p[i]!=p[i-1]){c.push_back(p[i]);first.push_back(i);}\n\
    \    const auto n=c.size();if(n>run_limit || n>20000)throw std::length_error(\"\
    flood interval DP budget\");\n    using Cell=std::array<int,2>;std::vector<Cell>d(n*n);\n\
    \    auto at=[&](std::size_t l,std::size_t r)->Cell&{return d[l*n+r];};\n    for(std::size_t\
    \ len=2;len<=n;++len)for(std::size_t l=0;l+len<=n;++l){\n        auto r=l+len-1;const\
    \ auto a=at(l+1,r),b=at(l,r-1);\n        at(l,r)={std::min(a[0]+(c[l]!=c[l+1]),a[1]+(c[l]!=c[r])),\n\
    \                 std::min(b[0]+(c[r]!=c[l]),b[1]+(c[r]!=c[r-1]))};\n    }\n \
    \   std::size_t l=0,r=n-1;const auto pair=at(l,r);\n    int side=(pair[1]+(c[r]!=final_color)<pair[0]+(c[l]!=final_color));std::vector<int>\
    \ reverse;\n    if(c[side?r:l]!=final_color)reverse.push_back(final_color);\n\
    \    while(l<r){\n        const int terminal=c[side?r:l],old=at(l,r)[side];\n\
    \        if(side)--r;else ++l;\n        const auto smaller=at(l,r);\n        side=smaller[0]+(c[l]!=terminal)==old?0:1;\n\
    \        if(c[side?r:l]!=terminal)reverse.push_back(terminal);\n    }\n    std::reverse(reverse.begin(),reverse.end());return\
    \ {first[l],reverse};\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingComponentFloodPaint.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingComponentFloodPaint.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct GrowingFloodAnswer{std::size_t seed;std::vector<int>\
    \ colors;};\n// Choose a seed once. Recolor its ENTIRE current maximal monochromatic\
    \ run.\ninline GrowingFloodAnswer growing_component_flood_paint(\n        std::span<const\
    \ int> p,int final_color,std::size_t run_limit=1500){\n    if(p.empty())return\
    \ {0,{}};\n    std::vector<int> c;std::vector<std::size_t> first;\n    for(std::size_t\
    \ i=0;i<p.size();++i)if(!i || p[i]!=p[i-1]){c.push_back(p[i]);first.push_back(i);}\n\
    \    const auto n=c.size();if(n>run_limit || n>20000)throw std::length_error(\"\
    flood interval DP budget\");\n    using Cell=std::array<int,2>;std::vector<Cell>d(n*n);\n\
    \    auto at=[&](std::size_t l,std::size_t r)->Cell&{return d[l*n+r];};\n    for(std::size_t\
    \ len=2;len<=n;++len)for(std::size_t l=0;l+len<=n;++l){\n        auto r=l+len-1;const\
    \ auto a=at(l+1,r),b=at(l,r-1);\n        at(l,r)={std::min(a[0]+(c[l]!=c[l+1]),a[1]+(c[l]!=c[r])),\n\
    \                 std::min(b[0]+(c[r]!=c[l]),b[1]+(c[r]!=c[r-1]))};\n    }\n \
    \   std::size_t l=0,r=n-1;const auto pair=at(l,r);\n    int side=(pair[1]+(c[r]!=final_color)<pair[0]+(c[l]!=final_color));std::vector<int>\
    \ reverse;\n    if(c[side?r:l]!=final_color)reverse.push_back(final_color);\n\
    \    while(l<r){\n        const int terminal=c[side?r:l],old=at(l,r)[side];\n\
    \        if(side)--r;else ++l;\n        const auto smaller=at(l,r);\n        side=smaller[0]+(c[l]!=terminal)==old?0:1;\n\
    \        if(c[side?r:l]!=terminal)reverse.push_back(terminal);\n    }\n    std::reverse(reverse.begin(),reverse.end());return\
    \ {first[l],reverse};\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GrowingComponentFloodPaint.hpp
  requiredBy:
  - tests/sequence_transforms/range_04.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GrowingComponentFloodPaint.hpp
layout: document
title: "\u6307\u5B9A\u70B9\u3092\u542B\u3080\u6975\u5927\u540C\u5024\u533A\u9593\u306E\
  \u4E00\u62EC\u4EE3\u5165\u306B\u3088\u308B\u7B49\u5024\u5316"
---

起点を一つ選び、そこを含む極大同色区間全体の塗り替えだけで指定色の一様列を作る。 最小手数の起点と塗り替え色列。

## API

`eez::daily::growing_component_flood_paint(p,final_color,run_limit)`

空列は seed=0・色列空（添字を使わない）。色は任意の int。圧縮後の連数が run_limit（既定 1500、ハード上限 20000）を越えると `std::length_error`。

**計算量：** 連数 $R$ として $O(N+R^2)$ 時間、$O(R^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/GrowingComponentFloodPaint.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,1};
    auto a=growing_component_flood_paint(p,1);
    assert(a.seed==1 && a.colors.size()==1);
}
~~~

## 成立する理由

同色連を一つに圧縮する。終端でない塗り替えでどちらの隣の色にも合わせない手は区間を広げず省略できる。区間 [l,r] を吸収し終え、現在色がいずれの端の元の色かを二状態にする。最後に左端または右端を加えた一つ小さい区間から、必要な色変更があるときだけ一手足す。同色の両側を一度に取る場合は、二つ目の取り込みが追加 0 手となる。最後の全体一色の塗り替えも候補に入れる。
