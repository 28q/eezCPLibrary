---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_05.cpp
    title: tests/sequence_transforms/range_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicLiteralRepaint.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicLiteralRepaint.hpp
  bundledCode: "#line 2 \"daily/algorithm/DyadicLiteralRepaint.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicLiteralRepaint.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct DyadicRepaintStroke{std::size_t\
    \ node;int color;};\nstruct DyadicRepaintAnswer{std::int64_t cost;std::vector<DyadicRepaintStroke>\
    \ strokes;};\n// Paint any non-disabled dyadic tree node in a single literal color\
    \ for its listed fee.\ninline std::optional<DyadicRepaintAnswer> dyadic_literal_repaint(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const int> price,std::size_t\
    \ cell_budget=4'000'000){\n    const auto n=p.size();if(n!=q.size() || (n && (n&(n-1))))return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max())/2)throw\
    \ std::length_error(\"sequence too long\");\n    if(price.size()!=2*n)return std::nullopt;\n\
    \    if(!n)return DyadicRepaintAnswer{0,{}};\n    std::vector<int> colors(q.begin(),q.end());std::sort(colors.begin(),colors.end());\n\
    \    colors.erase(std::unique(colors.begin(),colors.end()),colors.end());const\
    \ auto c=colors.size(),w=c+1;\n    if(w>cell_budget/(2*n))throw std::length_error(\"\
    dyadic color DP budget\");\n    constexpr auto inf=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::int64_t> d(2*n*w,inf);std::vector<bool> paint(2*n*w);\n\
    \    std::vector<std::size_t> best(2*n,c);\n    for(std::size_t v=2*n;--v;){\n\
    \        if(price[v]<-1)return std::nullopt;\n        auto get=[&](std::size_t\
    \ col)->std::int64_t{\n            if(v>=n)return (col==c?p[v-n]:colors[col])==q[v-n]?0:inf;\n\
    \            auto a=d[2*v*w+col],b=d[(2*v+1)*w+col];return a==inf || b==inf?inf:a+b;\n\
    \        };\n        std::int64_t cheapest=inf;\n        if(price[v]>=0)for(std::size_t\
    \ j=0;j<c;++j){\n            auto base=get(j);if(base!=inf && base+price[v]<cheapest){cheapest=base+price[v];best[v]=j;}\n\
    \        }\n        for(std::size_t j=0;j<w;++j){auto same=get(j);paint[v*w+j]=cheapest<same;d[v*w+j]=std::min(same,cheapest);}\n\
    \    }\n    if(d[w+c]==inf)return std::nullopt;\n    DyadicRepaintAnswer a{d[w+c],{}};std::vector<std::pair<std::size_t,std::size_t>>\
    \ todo;todo.emplace_back(1,c);\n    while(!todo.empty()){\n        auto [v,state]=todo.back();todo.pop_back();\n\
    \        if(paint[v*w+state]){state=best[v];a.strokes.push_back({v,colors[state]});}\n\
    \        if(v<n){todo.emplace_back(2*v+1,state);todo.emplace_back(2*v,state);}\n\
    \    }\n    return a;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicLiteralRepaint.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicLiteralRepaint.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct DyadicRepaintStroke{std::size_t\
    \ node;int color;};\nstruct DyadicRepaintAnswer{std::int64_t cost;std::vector<DyadicRepaintStroke>\
    \ strokes;};\n// Paint any non-disabled dyadic tree node in a single literal color\
    \ for its listed fee.\ninline std::optional<DyadicRepaintAnswer> dyadic_literal_repaint(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const int> price,std::size_t\
    \ cell_budget=4'000'000){\n    const auto n=p.size();if(n!=q.size() || (n && (n&(n-1))))return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max())/2)throw\
    \ std::length_error(\"sequence too long\");\n    if(price.size()!=2*n)return std::nullopt;\n\
    \    if(!n)return DyadicRepaintAnswer{0,{}};\n    std::vector<int> colors(q.begin(),q.end());std::sort(colors.begin(),colors.end());\n\
    \    colors.erase(std::unique(colors.begin(),colors.end()),colors.end());const\
    \ auto c=colors.size(),w=c+1;\n    if(w>cell_budget/(2*n))throw std::length_error(\"\
    dyadic color DP budget\");\n    constexpr auto inf=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::int64_t> d(2*n*w,inf);std::vector<bool> paint(2*n*w);\n\
    \    std::vector<std::size_t> best(2*n,c);\n    for(std::size_t v=2*n;--v;){\n\
    \        if(price[v]<-1)return std::nullopt;\n        auto get=[&](std::size_t\
    \ col)->std::int64_t{\n            if(v>=n)return (col==c?p[v-n]:colors[col])==q[v-n]?0:inf;\n\
    \            auto a=d[2*v*w+col],b=d[(2*v+1)*w+col];return a==inf || b==inf?inf:a+b;\n\
    \        };\n        std::int64_t cheapest=inf;\n        if(price[v]>=0)for(std::size_t\
    \ j=0;j<c;++j){\n            auto base=get(j);if(base!=inf && base+price[v]<cheapest){cheapest=base+price[v];best[v]=j;}\n\
    \        }\n        for(std::size_t j=0;j<w;++j){auto same=get(j);paint[v*w+j]=cheapest<same;d[v*w+j]=std::min(same,cheapest);}\n\
    \    }\n    if(d[w+c]==inf)return std::nullopt;\n    DyadicRepaintAnswer a{d[w+c],{}};std::vector<std::pair<std::size_t,std::size_t>>\
    \ todo;todo.emplace_back(1,c);\n    while(!todo.empty()){\n        auto [v,state]=todo.back();todo.pop_back();\n\
    \        if(paint[v*w+state]){state=best[v];a.strokes.push_back({v,colors[state]});}\n\
    \        if(v<n){todo.emplace_back(2*v+1,state);todo.emplace_back(2*v,state);}\n\
    \    }\n    return a;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DyadicLiteralRepaint.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DyadicLiteralRepaint.hpp
layout: document
title: "\u5B8C\u5168\u4E8C\u5206\u6728\u306E\u7BC0\u70B9\u533A\u9593\u3078\u306E\u4E00\
  \u62EC\u4EE3\u5165\u306B\u3088\u308B\u6700\u5C0F\u5909\u63DB\u8CBB\u7528"
---

完全二分木の節点に対応する区間を任意色で塗りつぶし、指定の配色へ変える。 最安の費用・節点・塗る色。

## API

`eez::daily::dyadic_literal_repaint(p,q,price,cell_budget)`

長さ N は 2 の冪（空列も可）。価格は 2N 要素、根 1、葉 N+i、−1 は禁止。予算は既定 4,000,000 表セル。不能・不正は `std::nullopt`、予算超過は `std::length_error`。

**計算量：** 目標色数 $C$ として $O(N\log N+NC)$ 時間、$O(NC)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DyadicLiteralRepaint.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4),q{2,2,3,3},c{0,10,1,1,7,7,7,7};
    auto a=dyadic_literal_repaint(p,q,c);
    assert(a && a->cost==2);
}
~~~

## 成立する理由

塗った後で祖先を塗ると子の以前の手は消える。非負費用なので祖先から子へ塗る形にしてよく、最終列に現れない色の塗りは不要。各節点で、祖先から引き継いだ色（または初期列のまま）ごとに、左右の最小費用和と、別の一色を一度塗って左右を解く費用を比較する。後者の最安色は引継色に依存せず全状態で再利用する。
