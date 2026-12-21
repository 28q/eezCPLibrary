---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_optimal_certificates.cpp
    title: tests/daily_graph_optimal_certificates.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-chromatic-number-dsatur.test.cpp
    title: verify/verify-yosupo-graph/yosupo-chromatic-number-dsatur.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/ExactGraphColoring.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ExactGraphColoring.hpp
  bundledCode: "#line 2 \"daily/graph/ExactGraphColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ExactGraphColoring.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct ExactColoring {\n    int color_count;\n    std::vector<int> color;  //\
    \ Colors numbered from zero.\n};\n\n// DSATUR branch and bound on n <= 63. Exponential\
    \ worst case.\ninline ExactColoring exact_graph_coloring(int n,std::span<const\
    \ std::pair<int,int>> edges) {\n    using Mask=std::uint64_t;\n    if (n<0 ||\
    \ n>63) throw std::invalid_argument(\"graph coloring requires 0 <= n <= 63\");\n\
    \    std::vector<Mask> adj(n);\n    auto bit=[](int u) { return Mask{1}<<u; };\n\
    \    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    graph coloring vertex\");\n        if (u==v) throw std::invalid_argument(\"self-loop\
    \ has no coloring\");\n        adj[u]|=bit(v); adj[v]|=bit(u);\n    }\n    const\
    \ Mask all=bit(n)-1;\n    std::vector<Mask> adjacent_colors(n);\n    std::vector<int>\
    \ now(n,-1);\n    auto pick=[&](Mask left) {\n        int u=-1,best_sat=-1,best_degree=-1;\n\
    \        for (Mask todo=left;todo;todo&=todo-1) {\n            const int v=std::countr_zero(todo);\n\
    \            const int sat=std::popcount(adjacent_colors[v]),degree=std::popcount(adj[v]&left);\n\
    \            if (sat>best_sat || (sat==best_sat && degree>best_degree)) {\n  \
    \              best_sat=sat; best_degree=degree; u=v;\n            }\n       \
    \ }\n        return u;\n    };\n    auto put=[&](int v,int c,Mask left) {\n  \
    \      Mask changed=0;\n        for (Mask todo=adj[v]&left;todo;todo&=todo-1)\
    \ {\n            const int w=std::countr_zero(todo);\n            if (!(adjacent_colors[w]&bit(c)))\
    \ {\n                adjacent_colors[w]|=bit(c); changed|=bit(w);\n          \
    \  }\n        }\n        now[v]=c;\n        return changed;\n    };\n    int colors=0;\n\
    \    for (Mask left=all;left;) {\n        const int v=pick(left),c=std::countr_one(adjacent_colors[v]);\n\
    \        left^=bit(v); put(v,c,left); colors=std::max(colors,c+1);\n    }\n  \
    \  ExactColoring best{colors,now};\n    std::fill(adjacent_colors.begin(),adjacent_colors.end(),0);\n\
    \    int lower=0;\n    for (int start=0;start<n;++start) {\n        int size=1;\n\
    \        for (Mask candidate=adj[start];candidate;) {\n            int choose=-1,\
    \ degree=-1;\n            for (Mask todo=candidate;todo;todo&=todo-1) {\n    \
    \            const int v=std::countr_zero(todo),d=std::popcount(adj[v]&candidate);\n\
    \                if (d>degree) { degree=d; choose=v; }\n            }\n      \
    \      ++size; candidate&=adj[choose];\n        }\n        lower=std::max(lower,size);\n\
    \    }\n    auto dfs=[&](auto&& self,Mask left,int used)->void {\n        if (lower==best.color_count\
    \ || used>=best.color_count) return;\n        if (!left) { best={used,now}; return;\
    \ }\n        const int v=pick(left);\n        left^=bit(v);\n        const Mask\
    \ allow=((bit(used)-1)&~adjacent_colors[v]) | (used+1<best.color_count ? bit(used)\
    \ : 0);\n        for (Mask colors_left=allow;colors_left && lower<best.color_count;colors_left&=colors_left-1)\
    \ {\n            const int c=std::countr_zero(colors_left);\n            const\
    \ Mask changes=put(v,c,left);\n            self(self,left,used+int(c==used));\n\
    \            for (Mask todo=changes;todo;todo&=todo-1) adjacent_colors[std::countr_zero(todo)]^=bit(c);\n\
    \        }\n    };\n    if (lower<best.color_count) dfs(dfs,all,0);\n    return\
    \ best;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ExactGraphColoring.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ExactGraphColoring.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct ExactColoring {\n    int color_count;\n    std::vector<int> color;  //\
    \ Colors numbered from zero.\n};\n\n// DSATUR branch and bound on n <= 63. Exponential\
    \ worst case.\ninline ExactColoring exact_graph_coloring(int n,std::span<const\
    \ std::pair<int,int>> edges) {\n    using Mask=std::uint64_t;\n    if (n<0 ||\
    \ n>63) throw std::invalid_argument(\"graph coloring requires 0 <= n <= 63\");\n\
    \    std::vector<Mask> adj(n);\n    auto bit=[](int u) { return Mask{1}<<u; };\n\
    \    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    graph coloring vertex\");\n        if (u==v) throw std::invalid_argument(\"self-loop\
    \ has no coloring\");\n        adj[u]|=bit(v); adj[v]|=bit(u);\n    }\n    const\
    \ Mask all=bit(n)-1;\n    std::vector<Mask> adjacent_colors(n);\n    std::vector<int>\
    \ now(n,-1);\n    auto pick=[&](Mask left) {\n        int u=-1,best_sat=-1,best_degree=-1;\n\
    \        for (Mask todo=left;todo;todo&=todo-1) {\n            const int v=std::countr_zero(todo);\n\
    \            const int sat=std::popcount(adjacent_colors[v]),degree=std::popcount(adj[v]&left);\n\
    \            if (sat>best_sat || (sat==best_sat && degree>best_degree)) {\n  \
    \              best_sat=sat; best_degree=degree; u=v;\n            }\n       \
    \ }\n        return u;\n    };\n    auto put=[&](int v,int c,Mask left) {\n  \
    \      Mask changed=0;\n        for (Mask todo=adj[v]&left;todo;todo&=todo-1)\
    \ {\n            const int w=std::countr_zero(todo);\n            if (!(adjacent_colors[w]&bit(c)))\
    \ {\n                adjacent_colors[w]|=bit(c); changed|=bit(w);\n          \
    \  }\n        }\n        now[v]=c;\n        return changed;\n    };\n    int colors=0;\n\
    \    for (Mask left=all;left;) {\n        const int v=pick(left),c=std::countr_one(adjacent_colors[v]);\n\
    \        left^=bit(v); put(v,c,left); colors=std::max(colors,c+1);\n    }\n  \
    \  ExactColoring best{colors,now};\n    std::fill(adjacent_colors.begin(),adjacent_colors.end(),0);\n\
    \    int lower=0;\n    for (int start=0;start<n;++start) {\n        int size=1;\n\
    \        for (Mask candidate=adj[start];candidate;) {\n            int choose=-1,\
    \ degree=-1;\n            for (Mask todo=candidate;todo;todo&=todo-1) {\n    \
    \            const int v=std::countr_zero(todo),d=std::popcount(adj[v]&candidate);\n\
    \                if (d>degree) { degree=d; choose=v; }\n            }\n      \
    \      ++size; candidate&=adj[choose];\n        }\n        lower=std::max(lower,size);\n\
    \    }\n    auto dfs=[&](auto&& self,Mask left,int used)->void {\n        if (lower==best.color_count\
    \ || used>=best.color_count) return;\n        if (!left) { best={used,now}; return;\
    \ }\n        const int v=pick(left);\n        left^=bit(v);\n        const Mask\
    \ allow=((bit(used)-1)&~adjacent_colors[v]) | (used+1<best.color_count ? bit(used)\
    \ : 0);\n        for (Mask colors_left=allow;colors_left && lower<best.color_count;colors_left&=colors_left-1)\
    \ {\n            const int c=std::countr_zero(colors_left);\n            const\
    \ Mask changes=put(v,c,left);\n            self(self,left,used+int(c==used));\n\
    \            for (Mask todo=changes;todo;todo&=todo-1) adjacent_colors[std::countr_zero(todo)]^=bit(c);\n\
    \        }\n    };\n    if (lower<best.color_count) dfs(dfs,all,0);\n    return\
    \ best;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/ExactGraphColoring.hpp
  requiredBy:
  - tests/daily_graph_optimal_certificates.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-chromatic-number-dsatur.test.cpp
documentation_of: daily/graph/ExactGraphColoring.hpp
layout: document
title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u53B3\u5BC6\u306A\u6700\u5C0F\u5F69\u8272"
---

無向グラフに対し、隣り合う頂点に異なる色を割り当てる最少色数と、それを達成する彩色を求める。

頂点数は 0 以上 63 以下。自己ループまたは頂点数上限違反は `std::invalid_argument`、範囲外の端点は `std::out_of_range`。並行辺は単辺と同様に扱う。最悪計算量は指数的なので、63 頂点すべてを高速に解けるとは限らない。

## API

`exact_graph_coloring(n, edges)` に無向辺を渡す。結果の `color_count` が最少色数、`color[v]` が頂点 $v$ の色番号（0 始まり）。頂点がなければ色数 0・配列空。頂点があれば辺がなくても色数は 1 以上。最適な色列が複数ある場合、辞書順最小などは保証しない。

## 計算量

DSATUR で次の頂点を選ぶ分枝限定法。貪欲彩色の上界と実際のクリークの下界で枝を刈る。探索は最悪 $O(N^{N+1})$、追加領域 $O(N)$。入力の読み込みは $O(M)$、貪欲な初期上下界の構築は最悪 $O(N^3)$（$M$ は重複を含む入力辺数）。

```cpp
#include "daily/graph/ExactGraphColoring.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2},{2,0} };
    auto c=eez::daily::exact_graph_coloring(3,e);
    return !(c.color_count==3 && c.color[0]!=c.color[1]);
}
```
