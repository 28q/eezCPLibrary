---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/SplitGraphEditing.hpp
    title: "\u5206\u5272\u30B0\u30E9\u30D5\u3078\u306E\u6700\u5C0F\u8FBA\u7DE8\u96C6\
      \ (SplitGraphEditing)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/SplitGraphEditing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SplitGraphEditing.hpp.html\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct SplitGraphEditing {\n    std::vector<int> clique;\n\
    \    std::vector<int> independent;\n    long long add = 0, remove = 0;\n    long\
    \ long edit_count() const { return add + remove; }\n    bool is_split() const\
    \ { return edit_count() == 0; }\n};\n\n// Loops are ignored and repeated edges\
    \ are treated as a single simple edge.\ninline SplitGraphEditing minimum_split_graph_editing(\n\
    \    int n, std::span<const std::pair<int,int>> edges) {\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative split graph size\");\n    std::vector<std::vector<int>>\
    \ rows(n);\n    for (auto [u,v] : edges) {\n        if (u < 0 || u >= n || v <\
    \ 0 || v >= n)\n            throw std::out_of_range(\"split graph endpoint\");\n\
    \        if (u > v) std::swap(u,v);\n        if (u != v) rows[u].push_back(v);\n\
    \    }\n    std::vector<int> seen(n,-1), degree(n);\n    for (int u = 0; u < n;\
    \ ++u) {\n        std::size_t unique = 0;\n        for (int v : rows[u]) if (seen[v]\
    \ != u) {\n            seen[v] = u;\n            rows[u][unique++] = v;\n    \
    \        ++degree[u]; ++degree[v];\n        }\n        rows[u].resize(unique);\n\
    \    }\n\n    std::vector<int> head(n,-1), next(n);\n    for (int u = n; u > 0;)\
    \ {\n        --u;\n        next[u] = head[degree[u]];\n        head[degree[u]]\
    \ = u;\n    }\n    SplitGraphEditing result;\n    std::vector<bool> in_clique(n);\n\
    \    int k = 0;\n    for (int d = n; d > 0;) {\n        --d;\n        for (int\
    \ u = head[d]; u != -1; u = next[u]) {\n            if (d >= k) {\n          \
    \      ++k;\n                result.clique.push_back(u);\n                in_clique[u]\
    \ = true;\n            } else {\n                result.independent.push_back(u);\n\
    \            }\n        }\n    }\n    // By the degree-order splittance identity,\
    \ this split minimizes the edits.\n    result.add = 1LL*k*(k-1)/2;\n    for (int\
    \ u = 0; u < n; ++u) for (int v : rows[u]) {\n        if (in_clique[u] && in_clique[v])\
    \ --result.add;\n        if (!in_clique[u] && !in_clique[v]) ++result.remove;\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_split_graph_editing.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nstatic\
    \ void check(int n,const std::vector<std::pair<int,int>>& input) {\n    std::vector<std::vector<bool>>\
    \ adj(n,std::vector<bool>(n));\n    for (auto [u,v]: input) if (u!=v) adj[u][v]=adj[v][u]=true;\n\
    \    auto cost=[&](int mask) {\n        int add=0, remove=0;\n        for (int\
    \ u=0;u<n;++u) for (int v=0;v<u;++v) {\n            const bool x=mask>>u&1, y=mask>>v&1;\n\
    \            if (x && y && !adj[u][v]) ++add;\n            if (!x && !y && adj[u][v])\
    \ ++remove;\n        }\n        return std::pair{add,remove};\n    };\n    int\
    \ optimum=999;\n    for (int mask=0;mask<(1<<n);++mask) {\n        const auto\
    \ [a,b]=cost(mask);\n        if (a+b<optimum) optimum=a+b;\n    }\n    const auto\
    \ got=minimum_split_graph_editing(n,input);\n    assert(got.edit_count()==optimum\
    \ && got.is_split()==(optimum==0));\n    int mask=0, cover=0;\n    for (int v:got.clique)\
    \ { assert(!(cover>>v&1)); mask|=1<<v; cover|=1<<v; }\n    for (int v:got.independent)\
    \ { assert(!(cover>>v&1)); cover|=1<<v; }\n    assert(cover==(1<<n)-1);\n    const\
    \ auto [a,b]=cost(mask);\n    assert(a==got.add && b==got.remove);\n    if (got.is_split())\
    \ {\n        for (int candidate=0;candidate<(1<<n);++candidate) {\n          \
    \  int size=0; bool clique=true;\n            for (int u=0;u<n;++u) if (candidate>>u&1)\
    \ {\n                ++size;\n                for (int v=0;v<u;++v) if ((candidate>>v&1)\
    \ && !adj[u][v]) clique=false;\n            }\n            if (clique) assert(size<=static_cast<int>(got.clique.size()));\n\
    \        }\n    }\n}\nint main() {\n    for (int n=0;n<=6;++n) for (int bits=0;bits<(1<<(n*(n-1)/2));++bits)\
    \ {\n        std::vector<std::pair<int,int>> edges;\n        int e=0;\n      \
    \  for (int u=0;u<n;++u) for (int v=0;v<u;++v,++e)\n            if (bits>>e&1)\
    \ edges.emplace_back(u,v);\n        check(n,edges);\n    }\n    std::mt19937 rng(968716);\n\
    \    for (int trial=0;trial<3500;++trial) {\n        int n=1+rng()%10;\n     \
    \   std::vector<std::pair<int,int>> edges;\n        for (int j=rng()%90;j;--j)\
    \ edges.emplace_back(rng()%n,rng()%n);\n        check(n,edges);\n    }\n    constexpr\
    \ int n=210000;\n    std::vector<std::pair<int,int>> star;\n    for (int i=1;i<n;++i)\
    \ { star.emplace_back(i,0); star.emplace_back(0,i); }\n    const auto got=minimum_split_graph_editing(n,star);\n\
    \    assert(got.is_split() && got.clique.size()==2);\n}\n"
  code: "#include \"../daily/graph/SplitGraphEditing.hpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing namespace eez::daily;\nstatic void check(int n,const std::vector<std::pair<int,int>>&\
    \ input) {\n    std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));\n\
    \    for (auto [u,v]: input) if (u!=v) adj[u][v]=adj[v][u]=true;\n    auto cost=[&](int\
    \ mask) {\n        int add=0, remove=0;\n        for (int u=0;u<n;++u) for (int\
    \ v=0;v<u;++v) {\n            const bool x=mask>>u&1, y=mask>>v&1;\n         \
    \   if (x && y && !adj[u][v]) ++add;\n            if (!x && !y && adj[u][v]) ++remove;\n\
    \        }\n        return std::pair{add,remove};\n    };\n    int optimum=999;\n\
    \    for (int mask=0;mask<(1<<n);++mask) {\n        const auto [a,b]=cost(mask);\n\
    \        if (a+b<optimum) optimum=a+b;\n    }\n    const auto got=minimum_split_graph_editing(n,input);\n\
    \    assert(got.edit_count()==optimum && got.is_split()==(optimum==0));\n    int\
    \ mask=0, cover=0;\n    for (int v:got.clique) { assert(!(cover>>v&1)); mask|=1<<v;\
    \ cover|=1<<v; }\n    for (int v:got.independent) { assert(!(cover>>v&1)); cover|=1<<v;\
    \ }\n    assert(cover==(1<<n)-1);\n    const auto [a,b]=cost(mask);\n    assert(a==got.add\
    \ && b==got.remove);\n    if (got.is_split()) {\n        for (int candidate=0;candidate<(1<<n);++candidate)\
    \ {\n            int size=0; bool clique=true;\n            for (int u=0;u<n;++u)\
    \ if (candidate>>u&1) {\n                ++size;\n                for (int v=0;v<u;++v)\
    \ if ((candidate>>v&1) && !adj[u][v]) clique=false;\n            }\n         \
    \   if (clique) assert(size<=static_cast<int>(got.clique.size()));\n        }\n\
    \    }\n}\nint main() {\n    for (int n=0;n<=6;++n) for (int bits=0;bits<(1<<(n*(n-1)/2));++bits)\
    \ {\n        std::vector<std::pair<int,int>> edges;\n        int e=0;\n      \
    \  for (int u=0;u<n;++u) for (int v=0;v<u;++v,++e)\n            if (bits>>e&1)\
    \ edges.emplace_back(u,v);\n        check(n,edges);\n    }\n    std::mt19937 rng(968716);\n\
    \    for (int trial=0;trial<3500;++trial) {\n        int n=1+rng()%10;\n     \
    \   std::vector<std::pair<int,int>> edges;\n        for (int j=rng()%90;j;--j)\
    \ edges.emplace_back(rng()%n,rng()%n);\n        check(n,edges);\n    }\n    constexpr\
    \ int n=210000;\n    std::vector<std::pair<int,int>> star;\n    for (int i=1;i<n;++i)\
    \ { star.emplace_back(i,0); star.emplace_back(0,i); }\n    const auto got=minimum_split_graph_editing(n,star);\n\
    \    assert(got.is_split() && got.clique.size()==2);\n}\n"
  dependsOn:
  - daily/graph/SplitGraphEditing.hpp
  isVerificationFile: false
  path: tests/daily_split_graph_editing.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_split_graph_editing.cpp
layout: document
redirect_from:
- /library/tests/daily_split_graph_editing.cpp
- /library/tests/daily_split_graph_editing.cpp.html
title: tests/daily_split_graph_editing.cpp
---
