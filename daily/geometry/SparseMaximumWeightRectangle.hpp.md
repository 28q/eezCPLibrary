---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_maximum_weight_rectangle.cpp
    title: tests/daily_sparse_maximum_weight_rectangle.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/SparseMaximumWeightRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SparseMaximumWeightRectangle.hpp
  bundledCode: "#line 2 \"daily/geometry/SparseMaximumWeightRectangle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SparseMaximumWeightRectangle.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RectangleWeightPoint {\n\
    \    std::int64_t x,y,weight;\n};\nstruct SparseMaximumWeightRectangle {\n   \
    \ std::int64_t sum,xmin,ymin,xmax,ymax;\n};\nenum class RectangleEmptyPolicy {\
    \ require_point, allow_empty };\n\ninline std::optional<SparseMaximumWeightRectangle>\
    \ sparse_maximum_weight_rectangle(\n    std::span<const RectangleWeightPoint>\
    \ points,\n    RectangleEmptyPolicy policy=RectangleEmptyPolicy::require_point)\
    \ {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n    if (points.empty())\
    \ return std::nullopt;\n    std::vector<I> xs,ys;\n    xs.reserve(points.size());\
    \ ys.reserve(points.size());\n    U pos=0,neg=0;\n    for (auto [x,y,w]:points)\
    \ {\n        xs.push_back(x); ys.push_back(y);\n        constexpr auto max=U(std::numeric_limits<I>::max());\n\
    \        if (w>=0) {\n            if (U(w)>max-pos) throw std::overflow_error(\"\
    rectangle positive weight sum\");\n            pos+=U(w);\n        } else {\n\
    \            const U abs=0-U(w);\n            if (abs>max+1-neg) throw std::overflow_error(\"\
    rectangle negative weight sum\");\n            neg+=abs;\n        }\n    }\n \
    \   auto compress=[](auto& a) {\n        std::sort(a.begin(),a.end());\n     \
    \   a.erase(std::unique(a.begin(),a.end()),a.end());\n    };\n    compress(xs);\
    \ compress(ys);\n    const bool transpose=xs.size()>ys.size();\n    if (transpose)\
    \ std::swap(xs,ys);\n    std::vector<std::vector<std::pair<std::size_t,I>>> columns(xs.size());\n\
    \    for (auto [x,y,w]:points) {\n        if (transpose) std::swap(x,y);\n   \
    \     auto i=std::lower_bound(xs.begin(),xs.end(),x)-xs.begin();\n        auto\
    \ j=std::lower_bound(ys.begin(),ys.end(),y)-ys.begin();\n        columns[i].emplace_back(j,w);\n\
    \    }\n    struct Segment { I sum=0; std::size_t lo=0,hi=0; };\n    struct Node\
    \ { bool used=false; Segment all,prefix,suffix,best; };\n    auto join=[](Segment\
    \ a,Segment b){return Segment{a.sum+b.sum,a.lo,b.hi};};\n    auto better=[](Segment\
    \ a,Segment b){return a.sum>=b.sum?a:b;};\n    auto combine=[&](Node a,Node b)\
    \ -> Node {\n        if (!a.used) return b;\n        if (!b.used) return a;\n\
    \        return {true,join(a.all,b.all),\n            better(a.prefix,join(a.all,b.prefix)),\n\
    \            better(b.suffix,join(a.suffix,b.all)),\n            better(better(a.best,b.best),join(a.suffix,b.prefix))};\n\
    \    };\n    std::vector<Node> tree;\n    std::size_t base=1;\n    while (base<ys.size())\
    \ {\n        if (base>tree.max_size()/2) throw std::length_error(\"rectangle index\
    \ too large\");\n        base*=2;\n    }\n    if (base>tree.max_size()/2) throw\
    \ std::length_error(\"rectangle index too large\");\n    tree.resize(2*base);\n\
    \    std::optional<SparseMaximumWeightRectangle> answer;\n    for (std::size_t\
    \ l=0;l<xs.size();++l) {\n        std::fill(tree.begin(),tree.end(),Node{});\n\
    \        for (std::size_t r=l;r<xs.size();++r) {\n            for (auto [j,w]:columns[r])\
    \ {\n                auto v=base+j;\n                const Segment s{tree[v].all.sum+w,j,j};\n\
    \                tree[v]={true,s,s,s,s};\n                for (v/=2;v;v/=2) tree[v]=combine(tree[2*v],tree[2*v+1]);\n\
    \            }\n            const auto [s,lo,hi]=tree[1].best;\n            if\
    \ (!answer || s>answer->sum) {\n                if (transpose) answer=SparseMaximumWeightRectangle{s,ys[lo],xs[l],ys[hi],xs[r]};\n\
    \                else answer=SparseMaximumWeightRectangle{s,xs[l],ys[lo],xs[r],ys[hi]};\n\
    \            }\n        }\n    }\n    if (policy==RectangleEmptyPolicy::allow_empty\
    \ && answer->sum<0) return std::nullopt;\n    return answer;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SparseMaximumWeightRectangle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SparseMaximumWeightRectangle.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RectangleWeightPoint {\n\
    \    std::int64_t x,y,weight;\n};\nstruct SparseMaximumWeightRectangle {\n   \
    \ std::int64_t sum,xmin,ymin,xmax,ymax;\n};\nenum class RectangleEmptyPolicy {\
    \ require_point, allow_empty };\n\ninline std::optional<SparseMaximumWeightRectangle>\
    \ sparse_maximum_weight_rectangle(\n    std::span<const RectangleWeightPoint>\
    \ points,\n    RectangleEmptyPolicy policy=RectangleEmptyPolicy::require_point)\
    \ {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n    if (points.empty())\
    \ return std::nullopt;\n    std::vector<I> xs,ys;\n    xs.reserve(points.size());\
    \ ys.reserve(points.size());\n    U pos=0,neg=0;\n    for (auto [x,y,w]:points)\
    \ {\n        xs.push_back(x); ys.push_back(y);\n        constexpr auto max=U(std::numeric_limits<I>::max());\n\
    \        if (w>=0) {\n            if (U(w)>max-pos) throw std::overflow_error(\"\
    rectangle positive weight sum\");\n            pos+=U(w);\n        } else {\n\
    \            const U abs=0-U(w);\n            if (abs>max+1-neg) throw std::overflow_error(\"\
    rectangle negative weight sum\");\n            neg+=abs;\n        }\n    }\n \
    \   auto compress=[](auto& a) {\n        std::sort(a.begin(),a.end());\n     \
    \   a.erase(std::unique(a.begin(),a.end()),a.end());\n    };\n    compress(xs);\
    \ compress(ys);\n    const bool transpose=xs.size()>ys.size();\n    if (transpose)\
    \ std::swap(xs,ys);\n    std::vector<std::vector<std::pair<std::size_t,I>>> columns(xs.size());\n\
    \    for (auto [x,y,w]:points) {\n        if (transpose) std::swap(x,y);\n   \
    \     auto i=std::lower_bound(xs.begin(),xs.end(),x)-xs.begin();\n        auto\
    \ j=std::lower_bound(ys.begin(),ys.end(),y)-ys.begin();\n        columns[i].emplace_back(j,w);\n\
    \    }\n    struct Segment { I sum=0; std::size_t lo=0,hi=0; };\n    struct Node\
    \ { bool used=false; Segment all,prefix,suffix,best; };\n    auto join=[](Segment\
    \ a,Segment b){return Segment{a.sum+b.sum,a.lo,b.hi};};\n    auto better=[](Segment\
    \ a,Segment b){return a.sum>=b.sum?a:b;};\n    auto combine=[&](Node a,Node b)\
    \ -> Node {\n        if (!a.used) return b;\n        if (!b.used) return a;\n\
    \        return {true,join(a.all,b.all),\n            better(a.prefix,join(a.all,b.prefix)),\n\
    \            better(b.suffix,join(a.suffix,b.all)),\n            better(better(a.best,b.best),join(a.suffix,b.prefix))};\n\
    \    };\n    std::vector<Node> tree;\n    std::size_t base=1;\n    while (base<ys.size())\
    \ {\n        if (base>tree.max_size()/2) throw std::length_error(\"rectangle index\
    \ too large\");\n        base*=2;\n    }\n    if (base>tree.max_size()/2) throw\
    \ std::length_error(\"rectangle index too large\");\n    tree.resize(2*base);\n\
    \    std::optional<SparseMaximumWeightRectangle> answer;\n    for (std::size_t\
    \ l=0;l<xs.size();++l) {\n        std::fill(tree.begin(),tree.end(),Node{});\n\
    \        for (std::size_t r=l;r<xs.size();++r) {\n            for (auto [j,w]:columns[r])\
    \ {\n                auto v=base+j;\n                const Segment s{tree[v].all.sum+w,j,j};\n\
    \                tree[v]={true,s,s,s,s};\n                for (v/=2;v;v/=2) tree[v]=combine(tree[2*v],tree[2*v+1]);\n\
    \            }\n            const auto [s,lo,hi]=tree[1].best;\n            if\
    \ (!answer || s>answer->sum) {\n                if (transpose) answer=SparseMaximumWeightRectangle{s,ys[lo],xs[l],ys[hi],xs[r]};\n\
    \                else answer=SparseMaximumWeightRectangle{s,xs[l],ys[lo],xs[r],ys[hi]};\n\
    \            }\n        }\n    }\n    if (policy==RectangleEmptyPolicy::allow_empty\
    \ && answer->sum<0) return std::nullopt;\n    return answer;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/SparseMaximumWeightRectangle.hpp
  requiredBy:
  - tests/daily_sparse_maximum_weight_rectangle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SparseMaximumWeightRectangle.hpp
layout: document
title: "\u758E\u306A\u91CD\u307F\u4ED8\u304D\u70B9\u96C6\u5408\u306E\u6700\u5927\u548C\
  \u9577\u65B9\u5F62"
---

## 問題

平面上の整数点と符号付き重みが与えられる。点を1個以上含む軸平行閉長方形のうち、内部と境界にある点の重みの総和が最大のものを求める。

## API

- `sparse_maximum_weight_rectangle(points, policy)`：`RectangleWeightPoint{x,y,weight}` の列。結果は `sum,xmin,ymin,xmax,ymax`。同一点の重みはすべて数える。境界も含むため点・線分の形（幅または高さが0）でもよい。返す各境界は、有効な入力座標から選ぶ。
- 既定の `RectangleEmptyPolicy::require_point` では点がない入力だけ `nullopt`。`allow_empty` では負の最適値のときも `nullopt`（点を含まない長方形を選び、和は0）。非空解の最適値が0なら `allow_empty` でも非空の結果を返す。
- 複数の最適解があればどれか1つを返す。座標は符号付き64ビット全域。全入力の正重みの和と負重みの和がそれぞれ符号付き64ビットに収まらなければ `std::overflow_error`。同座標で正負の重みが打ち消し合っても、正負の総和は別々に検査する。

~~~cpp
#include "daily/geometry/SparseMaximumWeightRectangle.hpp"
#include <cassert>
int main() {
    const eez::daily::RectangleWeightPoint p[] = { {0,0,-9}, {0,2,5}, {2,2,6} };
    const auto a=eez::daily::sparse_maximum_weight_rectangle(p);
    assert(a && a->sum==11 && a->ymin==2 && a->ymax==2);
}
~~~

## 計算量

点数を $N$、異なる座標数が少ない軸を $U$、もう一方を $V$ とする。
時間 $O(N\log N + UN\log(V+1))$、追加領域 $O(N)$。

一方の座標の区間を順に伸ばし、直交する軸上で点を含む最大部分和を点更新セグメント木で保つ。座標圧縮後の密な $U\times V$ 行列は用意しない。
