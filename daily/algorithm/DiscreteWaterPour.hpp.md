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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiscreteWaterPour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscreteWaterPour.hpp
  bundledCode: "#line 2 \"daily/algorithm/DiscreteWaterPour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiscreteWaterPour.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <set>\n#include <iterator>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n// A droplet seeks downhill first to the\
    \ left, then right; among equal minima it\n// stops at the nearest cell in the\
    \ chosen direction, or the source if no drop.\ninline std::optional<std::vector<std::int64_t>>\
    \ discrete_water_pour(\n        std::span<const int> p,std::size_t source,std::size_t\
    \ volume,std::size_t budget=2'000'000){\n    if(source>=p.size())return std::nullopt;\n\
    \    if(volume>budget || volume>std::size_t(std::numeric_limits<std::int64_t>::max()-std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"water event budget\");\n    std::vector<std::int64_t>\
    \ h(p.begin(),p.end());std::set<std::size_t> up,down;\n    auto update=[&](std::size_t\
    \ i){\n        if(i+1==h.size())return;\n        up.erase(i);down.erase(i);if(h[i]<h[i+1])up.insert(i);if(h[i]>h[i+1])down.insert(i);\n\
    \    };\n    for(std::size_t i=0;i<h.size();++i)update(i);\n    for(std::size_t\
    \ t=0;t<volume;++t){\n        auto a=down.lower_bound(source);const auto l=(a==down.begin()?0:*std::prev(a)+1);\n\
    \        auto x=up.lower_bound(l);auto place=source;\n        if(x!=up.end() &&\
    \ *x<source)place=*x;\n        else{\n            x=up.lower_bound(source);const\
    \ auto r=(x==up.end()?h.size()-1:*x);a=down.lower_bound(r);\n            if(a!=down.begin()\
    \ && *std::prev(a)>=source)place=*std::prev(a)+1;\n        }\n        ++h[place];if(place)update(place-1);update(place);\n\
    \    }return h;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscreteWaterPour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiscreteWaterPour.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <set>\n#include <iterator>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n// A droplet seeks downhill first to the\
    \ left, then right; among equal minima it\n// stops at the nearest cell in the\
    \ chosen direction, or the source if no drop.\ninline std::optional<std::vector<std::int64_t>>\
    \ discrete_water_pour(\n        std::span<const int> p,std::size_t source,std::size_t\
    \ volume,std::size_t budget=2'000'000){\n    if(source>=p.size())return std::nullopt;\n\
    \    if(volume>budget || volume>std::size_t(std::numeric_limits<std::int64_t>::max()-std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"water event budget\");\n    std::vector<std::int64_t>\
    \ h(p.begin(),p.end());std::set<std::size_t> up,down;\n    auto update=[&](std::size_t\
    \ i){\n        if(i+1==h.size())return;\n        up.erase(i);down.erase(i);if(h[i]<h[i+1])up.insert(i);if(h[i]>h[i+1])down.insert(i);\n\
    \    };\n    for(std::size_t i=0;i<h.size();++i)update(i);\n    for(std::size_t\
    \ t=0;t<volume;++t){\n        auto a=down.lower_bound(source);const auto l=(a==down.begin()?0:*std::prev(a)+1);\n\
    \        auto x=up.lower_bound(l);auto place=source;\n        if(x!=up.end() &&\
    \ *x<source)place=*x;\n        else{\n            x=up.lower_bound(source);const\
    \ auto r=(x==up.end()?h.size()-1:*x);a=down.lower_bound(r);\n            if(a!=down.begin()\
    \ && *std::prev(a)>=source)place=*std::prev(a)+1;\n        }\n        ++h[place];if(place)update(place-1);update(place);\n\
    \    }return h;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiscreteWaterPour.hpp
  requiredBy:
  - tests/sequence_transforms/range_08.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiscreteWaterPour.hpp
layout: document
title: "\u6307\u5B9A\u59CB\u70B9\u304B\u3089\u306E\u5DE6\u512A\u5148\u975E\u5897\u52A0\
  \u7D4C\u8DEF\u4E0A\u306E\u6700\u5C0F\u5024\u3078\u306E\u5358\u4F4D\u52A0\u7B97\u53CD\
  \u5FA9"
---

整数列と始点 s に対し、現在値が非増加となる隣接移動で s から左側に到達できる最小値の位置を探す。s より真に低い位置があれば最も s に近い最小位置へ1を加える。なければ同様に右を調べ、左右ともなければ s に1を加える。指定回数後の列を求める。 最終高さの列。

## API

`eez::daily::discrete_water_pour(p,source,volume,budget)`

流れる途中で登れない。一方で低い地点が複数並ぶならその方向で注水点に最も近い最小地点に止まる。下れる場所がなければ注水点に止まる。予算超過は std::length_error、既定 200 万滴。

**計算量：** 水滴数 $V$ として $O((N+V)\log(N+2))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DiscreteWaterPour.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,0,0,2};
    auto a=discrete_water_pour(p,3,1);
    assert(a && (*a)[2]==1 && (*a)[1]==0);
}
~~~

## 成立する理由

各隣接辺の上り・下りを二つの順序集合で管理する。左へ届く限界は直前の下り辺の右、そこで最小の台地の右端は範囲内最初の上り辺。左に下れなければ対称に右を調べる。停止点を 1 上げると変わるのは両隣の二辺だけ。
