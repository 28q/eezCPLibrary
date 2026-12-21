---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_circular_maximin_spacing.cpp
    title: tests/daily_circular_maximin_spacing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/CircularMaximinSpacing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CircularMaximinSpacing.hpp
  bundledCode: "#line 2 \"daily/geometry/CircularMaximinSpacing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CircularMaximinSpacing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass CircularMaximinSpacing {\n\
    public:\n    using U=std::uint64_t;\n    struct Result { U gap; std::vector<std::size_t>\
    \ indices; };\nprivate:\n    using Z=std::size_t;\n    U circumference_;\n   \
    \ std::vector<std::pair<U,Z>> order_;\n\n    // i<j<=i+n, i,j in the doubled index\
    \ space, without doubling coordinates.\n    U distance(Z i,Z j) const {\n    \
    \    const auto n=order_.size();\n        const auto a=order_[i%n].first,b=order_[j%n].first;\n\
    \        return i/n==j/n?b-a:(circumference_-a)+b;\n    }\n    std::vector<Z>\
    \ successors(U gap) const {\n        const auto n=order_.size(),m=2*n;\n     \
    \   std::vector<Z> next(m,m);\n        for (Z i=0,j=0;i<m;++i) {\n           \
    \ j=std::max(j,i+1);\n            while (j<m && j-i<n && distance(i,j)<gap) ++j;\n\
    \            next[i]=j;\n        }\n        return next;\n    }\n    std::optional<Z>\
    \ feasible(const std::vector<Z>& next,Z k,U gap) const {\n        const auto n=order_.size(),m=next.size();\n\
    \        std::vector<Z> first(m+1,m),sibling(m,m);\n        for (Z i=0;i<m;++i)\
    \ {\n            sibling[i]=first[next[i]];\n            first[next[i]]=i;\n \
    \       }\n        std::vector<Z> path{m};\n        for (auto v=first[m];v!=m;)\
    \ {\n            path.push_back(v);\n            if (v<n && path.size()>k) {\n\
    \                const auto last=path[path.size()-k];\n                if (last<v+n\
    \ && circumference_-distance(v,last)>=gap) return v;\n            }\n        \
    \    if (first[v]!=m) { v=first[v]; continue; }\n            v=m;\n          \
    \  while (path.size()>1) {\n                const auto u=path.back();\n      \
    \          path.pop_back();\n                if (sibling[u]!=m) { v=sibling[u];\
    \ break; }\n            }\n        }\n        return std::nullopt;\n    }\npublic:\n\
    \    CircularMaximinSpacing(U circumference,std::span<const U> positions)\n  \
    \      : circumference_(circumference) {\n        if (!circumference) throw std::invalid_argument(\"\
    zero circumference\");\n        if (positions.size()>(std::numeric_limits<Z>::max()-1)/2)\n\
    \            throw std::length_error(\"too many circular positions\");\n     \
    \   order_.reserve(positions.size());\n        for (Z i=0;i<positions.size();++i)\
    \ {\n            if (positions[i]>=circumference) throw std::out_of_range(\"circular\
    \ position outside track\");\n            order_.emplace_back(positions[i],i);\n\
    \        }\n        std::sort(order_.begin(),order_.end());\n    }\n\n    std::optional<Result>\
    \ solve(Z k) const {\n        if (!k) throw std::invalid_argument(\"choose at\
    \ least one circular position\");\n        if (k>order_.size()) return std::nullopt;\n\
    \        if (k==1) return Result{circumference_,{order_.front().second}};\n  \
    \      U l=0,r=circumference_/k;\n        while (l<r) {\n            const auto\
    \ d=r-l,mid=l+d/2+d%2;\n            if (feasible(successors(mid),k,mid)) l=mid;\n\
    \            else r=mid-1;\n        }\n        const auto next=successors(l);\n\
    \        auto v=*feasible(next,k,l);\n        Result out{l,{}};\n        out.indices.reserve(k);\n\
    \        for (Z i=0;i<k;++i) {\n            out.indices.push_back(order_[v%order_.size()].second);\n\
    \            if (i+1<k) v=next[v];\n        }\n        return out;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CircularMaximinSpacing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/CircularMaximinSpacing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass CircularMaximinSpacing {\n\
    public:\n    using U=std::uint64_t;\n    struct Result { U gap; std::vector<std::size_t>\
    \ indices; };\nprivate:\n    using Z=std::size_t;\n    U circumference_;\n   \
    \ std::vector<std::pair<U,Z>> order_;\n\n    // i<j<=i+n, i,j in the doubled index\
    \ space, without doubling coordinates.\n    U distance(Z i,Z j) const {\n    \
    \    const auto n=order_.size();\n        const auto a=order_[i%n].first,b=order_[j%n].first;\n\
    \        return i/n==j/n?b-a:(circumference_-a)+b;\n    }\n    std::vector<Z>\
    \ successors(U gap) const {\n        const auto n=order_.size(),m=2*n;\n     \
    \   std::vector<Z> next(m,m);\n        for (Z i=0,j=0;i<m;++i) {\n           \
    \ j=std::max(j,i+1);\n            while (j<m && j-i<n && distance(i,j)<gap) ++j;\n\
    \            next[i]=j;\n        }\n        return next;\n    }\n    std::optional<Z>\
    \ feasible(const std::vector<Z>& next,Z k,U gap) const {\n        const auto n=order_.size(),m=next.size();\n\
    \        std::vector<Z> first(m+1,m),sibling(m,m);\n        for (Z i=0;i<m;++i)\
    \ {\n            sibling[i]=first[next[i]];\n            first[next[i]]=i;\n \
    \       }\n        std::vector<Z> path{m};\n        for (auto v=first[m];v!=m;)\
    \ {\n            path.push_back(v);\n            if (v<n && path.size()>k) {\n\
    \                const auto last=path[path.size()-k];\n                if (last<v+n\
    \ && circumference_-distance(v,last)>=gap) return v;\n            }\n        \
    \    if (first[v]!=m) { v=first[v]; continue; }\n            v=m;\n          \
    \  while (path.size()>1) {\n                const auto u=path.back();\n      \
    \          path.pop_back();\n                if (sibling[u]!=m) { v=sibling[u];\
    \ break; }\n            }\n        }\n        return std::nullopt;\n    }\npublic:\n\
    \    CircularMaximinSpacing(U circumference,std::span<const U> positions)\n  \
    \      : circumference_(circumference) {\n        if (!circumference) throw std::invalid_argument(\"\
    zero circumference\");\n        if (positions.size()>(std::numeric_limits<Z>::max()-1)/2)\n\
    \            throw std::length_error(\"too many circular positions\");\n     \
    \   order_.reserve(positions.size());\n        for (Z i=0;i<positions.size();++i)\
    \ {\n            if (positions[i]>=circumference) throw std::out_of_range(\"circular\
    \ position outside track\");\n            order_.emplace_back(positions[i],i);\n\
    \        }\n        std::sort(order_.begin(),order_.end());\n    }\n\n    std::optional<Result>\
    \ solve(Z k) const {\n        if (!k) throw std::invalid_argument(\"choose at\
    \ least one circular position\");\n        if (k>order_.size()) return std::nullopt;\n\
    \        if (k==1) return Result{circumference_,{order_.front().second}};\n  \
    \      U l=0,r=circumference_/k;\n        while (l<r) {\n            const auto\
    \ d=r-l,mid=l+d/2+d%2;\n            if (feasible(successors(mid),k,mid)) l=mid;\n\
    \            else r=mid-1;\n        }\n        const auto next=successors(l);\n\
    \        auto v=*feasible(next,k,l);\n        Result out{l,{}};\n        out.indices.reserve(k);\n\
    \        for (Z i=0;i<k;++i) {\n            out.indices.push_back(order_[v%order_.size()].second);\n\
    \            if (i+1<k) v=next[v];\n        }\n        return out;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/CircularMaximinSpacing.hpp
  requiredBy:
  - tests/daily_circular_maximin_spacing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/CircularMaximinSpacing.hpp
layout: document
title: "\u5186\u5468\u4E0A\u3067\u306E\u6700\u5C0F\u9593\u9694\u306E\u6700\u5927\u5316"
---

## 問題

周長 $C$ の円周上に候補点が並んでいる。異なる入力番号から $K$ 個を選び、円周順で隣り合う選択点間の最小弧長を最大化する。座標が増える向きの弧長を使い、最後から最初への折り返しも含む。弦長ではない。

## API

- `CircularMaximinSpacing(circumference, positions)`：周長は正、候補座標は $[0,C)$。周長と座標は符号なし64ビット。周長0は `std::invalid_argument`、候補座標が $[0,C)$ の外なら `std::out_of_range`。同座標の候補も別の入力番号として扱う。
- `solve(k)`：最大の最小間隔 `gap` と、円周順（座標0をまたぎ得る）の元の0始まり入力番号 `indices`。 $K>N$ なら `nullopt`。 $K=1$ の間隔は $C$、 $K=0$ は `std::invalid_argument`。同じ最適値なら一例だけ返す。
- 同じ入力番号を2度選ばない。同座標の複数候補を選ぶと最小間隔は0。

~~~cpp
#include "daily/geometry/CircularMaximinSpacing.hpp"
#include <cassert>
int main() {
    const std::uint64_t p[] = {0,2,4,9};
    const eez::daily::CircularMaximinSpacing index(12,p);
    const auto r=index.solve(3);
    assert(r && r->gap==3 && r->indices.size()==3);
}
~~~

## 計算量

候補数 $N\ge2$ で構築時間 $O(N\log N)$、領域 $O(N)$。$2\le K\le N$ の照会で $B$ を $\lfloor C/K\rfloor$ のビット数とすると、時間 $O((B+1)N)$、追加領域 $O(N)$。$B=0$ でも復元で走査する。$K=1$ または $K>N$ は定数時間。

最小間隔を固定すると、始点ごとに最も早く次の点を選ぶ貪欲法が最終点を最も手前にする。全始点から $K-1$ 回後の点を、次の点への辺を逆向きにたどる木の深さ優先探索で調べる。
