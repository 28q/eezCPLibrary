---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_mesh_and_incidence.cpp
    title: tests/daily_mesh_and_incidence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/LineArrangementRegions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LineArrangementRegions.hpp
  bundledCode: "#line 2 \"daily/geometry/LineArrangementRegions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/LineArrangementRegions.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct IntegerPlaneLine {std::int64_t a,b,c;}; // ax+by+c =\
    \ 0\nstruct LineArrangementRegionCounts {\n    std::uint64_t total;\n    std::vector<std::uint64_t>\
    \ added;\n};\n\ninline LineArrangementRegionCounts line_arrangement_regions(std::span<const\
    \ IntegerPlaneLine> lines){\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    using Key=std::tuple<I,I,I>;\n    std::set<Key> unique;\n    LineArrangementRegionCounts\
    \ out{1,{}};\n    out.added.reserve(lines.size());\n    for(auto [a,b,c]:lines){\n\
    \        constexpr I lim=1'000'000'000;\n        if(a<-lim||a>lim||b<-lim||b>lim||c<-lim||c>lim||(!a&&!b))\n\
    \            throw std::invalid_argument(\"invalid integer plane line\");\n  \
    \      const auto g=std::gcd(std::gcd(a,b),c);\n        a/=g;b/=g;c/=g;\n    \
    \    if(a<0||(!a&&b<0)){a=-a;b=-b;c=-c;}\n        auto [it,inserted]=unique.emplace(a,b,c);\n\
    \        if(!inserted){out.added.push_back(0);continue;}\n        std::set<Key>\
    \ points;\n        for(auto jt=unique.begin();jt!=unique.end();++jt){\n      \
    \      if(jt==it)continue;\n            auto [p,q,r]=*jt;\n            auto d=a*q-b*p;\n\
    \            if(!d)continue;\n            auto x=b*r-c*q,y=c*p-a*r;\n        \
    \    auto gcd=std::gcd(std::gcd(x,y),d);\n            if(d<0)gcd=-gcd;\n     \
    \       points.emplace(x/gcd,y/gcd,d/gcd);\n        }\n        if(points.size()>=std::numeric_limits<U>::max()-out.total)\n\
    \            throw std::overflow_error(\"line arrangement region count\");\n \
    \       const U n=U(points.size())+1;\n        out.total+=n;\n        out.added.push_back(n);\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LineArrangementRegions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/LineArrangementRegions.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct IntegerPlaneLine {std::int64_t a,b,c;}; // ax+by+c =\
    \ 0\nstruct LineArrangementRegionCounts {\n    std::uint64_t total;\n    std::vector<std::uint64_t>\
    \ added;\n};\n\ninline LineArrangementRegionCounts line_arrangement_regions(std::span<const\
    \ IntegerPlaneLine> lines){\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    using Key=std::tuple<I,I,I>;\n    std::set<Key> unique;\n    LineArrangementRegionCounts\
    \ out{1,{}};\n    out.added.reserve(lines.size());\n    for(auto [a,b,c]:lines){\n\
    \        constexpr I lim=1'000'000'000;\n        if(a<-lim||a>lim||b<-lim||b>lim||c<-lim||c>lim||(!a&&!b))\n\
    \            throw std::invalid_argument(\"invalid integer plane line\");\n  \
    \      const auto g=std::gcd(std::gcd(a,b),c);\n        a/=g;b/=g;c/=g;\n    \
    \    if(a<0||(!a&&b<0)){a=-a;b=-b;c=-c;}\n        auto [it,inserted]=unique.emplace(a,b,c);\n\
    \        if(!inserted){out.added.push_back(0);continue;}\n        std::set<Key>\
    \ points;\n        for(auto jt=unique.begin();jt!=unique.end();++jt){\n      \
    \      if(jt==it)continue;\n            auto [p,q,r]=*jt;\n            auto d=a*q-b*p;\n\
    \            if(!d)continue;\n            auto x=b*r-c*q,y=c*p-a*r;\n        \
    \    auto gcd=std::gcd(std::gcd(x,y),d);\n            if(d<0)gcd=-gcd;\n     \
    \       points.emplace(x/gcd,y/gcd,d/gcd);\n        }\n        if(points.size()>=std::numeric_limits<U>::max()-out.total)\n\
    \            throw std::overflow_error(\"line arrangement region count\");\n \
    \       const U n=U(points.size())+1;\n        out.total+=n;\n        out.added.push_back(n);\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/LineArrangementRegions.hpp
  requiredBy:
  - tests/daily_mesh_and_incidence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/LineArrangementRegions.hpp
layout: document
title: "\u76F4\u7DDA\u914D\u7F6E\u3067\u5E73\u9762\u304C\u5206\u5272\u3055\u308C\u308B\
  \u9818\u57DF\u6570"
---

## 問題

平面上の直線の列に対して、直線を順に追加したときの領域数の増加と、最終的な領域数を求める。

## API

- `line_arrangement_regions(lines)`：`total` は最終領域数、`added[i]` は直線 $i$（0-indexed）による増加。最初の平面を1領域と数えるため、入力が空なら `total=1` で `added` は空。
- `IntegerPlaneLine{a,b,c}` は $ax+by+c=0$。係数は絶対値 $10^9$ 以下、$a,b$ は同時に0でないこと。範囲外の係数や $a=b=0$ は `std::invalid_argument`。係数の符号や倍率が異なっても同一直線なら増加は0。領域数が符号なし64ビットを超えると `std::overflow_error`。

新しい直線上にある相異なる交点を正規化した有理座標で列挙し、交点数に1を足す。複数直線の共点や平行線にも対応。
入力数 $N$、異なる直線数 $U$ に対して時間 $O((N+U^2)\log U)$。返却する増加列は $O(N)$、それを除く追加領域は $O(U)$。

空入力の時間・追加領域は定数。異なる直線が1本なら時間 $O(N)$。

## 適用例

「直線を1本ずつ引いたとき、平行・重複・3本以上の共点も含めて平面の領域を数える」。
