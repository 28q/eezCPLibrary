---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/ExactGraphColoring.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u53B3\u5BC6\u306A\u6700\u5C0F\u5F69\
      \u8272"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/chromatic_number
    links:
    - https://judge.yosupo.jp/problem/chromatic_number
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-chromatic-number-dsatur.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/chromatic_number\"\n#line\
    \ 2 \"daily/graph/ExactGraphColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ExactGraphColoring.hpp.html\n\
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
    \ best;\n}\n}  // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-chromatic-number-dsatur.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n\
    \    std::vector<std::pair<int,int>> edges(m);\n    for (auto& [u,v]:edges) std::cin>>u>>v;\n\
    \    std::cout<<eez::daily::exact_graph_coloring(n,edges).color_count<<'\\n';\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/chromatic_number\"\n#include\
    \ \"../../daily/graph/ExactGraphColoring.hpp\"\n#include <iostream>\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int\
    \ n,m;\n    if (!(std::cin>>n>>m)) return 0;\n    std::vector<std::pair<int,int>>\
    \ edges(m);\n    for (auto& [u,v]:edges) std::cin>>u>>v;\n    std::cout<<eez::daily::exact_graph_coloring(n,edges).color_count<<'\\\
    n';\n}\n"
  dependsOn:
  - daily/graph/ExactGraphColoring.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-chromatic-number-dsatur.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-chromatic-number-dsatur.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-chromatic-number-dsatur.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-chromatic-number-dsatur.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-chromatic-number-dsatur.test.cpp
---
