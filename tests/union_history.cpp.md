---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/UnionHistory.hpp
    title: "\u8FBA\u3092\u8FFD\u52A0\u3057\u305F\u5C65\u6B74\u306E\u9023\u7D50\u6210\
      \u5206\u3092\u8ABF\u3079\u308B (UnionHistory)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/UnionHistory.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionHistory.hpp.html\n\
    \n#include <bit>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Prefix 0 has no edges. Every attempted union consumes a prefix step.\nclass\
    \ UnionHistory {\n    int n_, attempts_;\n    std::vector<std::vector<int>> up;\n\
    \    std::vector<int> time, sizes, depth, root;\n\n    void check_vertex(int v)\
    \ const {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"invalid vertex\"\
    );\n    }\n\npublic:\n    UnionHistory(int n, std::span<const std::pair<int,int>>\
    \ attempts)\n        : n_(n), attempts_(0) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative vertex count\");\n        if (n > std::numeric_limits<int>::max()/2 ||\n\
    \            attempts.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"union history too large\");\n        attempts_\
    \ = int(attempts.size());\n        std::vector<int> parent(n,-1), node(n);\n \
    \       up.emplace_back(n,-1);\n        time.assign(n,0);\n        sizes.assign(n,1);\n\
    \        for (int v=0; v<n; ++v) node[v]=v;\n        auto leader = [&](int v)\
    \ {\n            int r=v;\n            while (parent[r]>=0) r=parent[r];\n   \
    \         while (v!=r) {\n                int p=parent[v]; parent[v]=r; v=p;\n\
    \            }\n            return r;\n        };\n        for (int i=0; i<attempts_;\
    \ ++i) {\n            auto [u,v]=attempts[i];\n            check_vertex(u); check_vertex(v);\n\
    \            int a=leader(u), b=leader(v);\n            if (a==b) continue;\n\
    \            if (parent[a]>parent[b]) std::swap(a,b);\n            const int created=int(time.size());\n\
    \            up[0][node[a]]=up[0][node[b]]=created;\n            up[0].push_back(-1);\n\
    \            time.push_back(i+1);\n            parent[a]+=parent[b];\n       \
    \     parent[b]=a;\n            node[a]=created;\n            sizes.push_back(-parent[a]);\n\
    \        }\n        const int nodes=int(time.size());\n        depth.resize(nodes);\n\
    \        root.resize(nodes);\n        for (int v=nodes; v-- > 0;) {\n        \
    \    int p=up[0][v];\n            root[v]=p<0 ? v : root[p];\n            depth[v]=p<0\
    \ ? 0 : depth[p]+1;\n        }\n        const int levels=std::bit_width(unsigned(nodes));\n\
    \        for (int k=1; k<levels; ++k) {\n            up.emplace_back(nodes,-1);\n\
    \            for (int v=0; v<nodes; ++v) {\n                int p=up[k-1][v];\n\
    \                if (p>=0) up[k][v]=up[k-1][p];\n            }\n        }\n  \
    \  }\n\n    // Opaque ID: two vertices are connected at the same prefix iff equal.\n\
    \    int component(int v, int prefix) const {\n        check_vertex(v);\n    \
    \    if (prefix<0 || prefix>attempts_) throw std::out_of_range(\"invalid prefix\"\
    );\n        for (int k=int(up.size()); k-- > 0;) {\n            int p=up[k][v];\n\
    \            if (p>=0 && time[p]<=prefix) v=p;\n        }\n        return v;\n\
    \    }\n    int component_size(int v, int prefix) const {\n        return sizes[component(v,prefix)];\n\
    \    }\n    std::optional<int> first_connected(int u, int v) const {\n       \
    \ check_vertex(u); check_vertex(v);\n        if (root[u]!=root[v]) return std::nullopt;\n\
    \        if (depth[u]<depth[v]) std::swap(u,v);\n        const unsigned delta=depth[u]-depth[v];\n\
    \        for (int k=int(up.size()); k-- > 0;)\n            if ((delta>>k)&1u)\
    \ u=up[k][u];\n        if (u==v) return time[u];\n        for (int k=int(up.size());\
    \ k-- > 0;)\n            if (up[k][u]!=up[k][v]) {\n                u=up[k][u];\n\
    \                v=up[k][v];\n            }\n        return time[up[0][u]];\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/union_history.cpp\"\n\
    \n#include <algorithm>\n#include <cassert>\n#include <queue>\n#include <random>\n\
    \nusing eez::daily::UnionHistory;\nusing Edges=std::vector<std::pair<int,int>>;\n\
    \nint main() {\n    std::mt19937 rng(87281);\n    for(int t=0;t<1500;++t) {\n\
    \        const int n=rng()%13,m=n?rng()%25:0;\n        Edges edges(m);\n     \
    \   for(auto& [a,b]:edges) { a=rng()%n; b=rng()%n; }\n        UnionHistory h(n,edges);\n\
    \        std::vector<std::vector<std::optional<int>>> first(\n            n,std::vector<std::optional<int>>(n));\n\
    \        for(int prefix=0;prefix<=m;++prefix) {\n            std::vector<std::vector<int>>\
    \ g(n);\n            for(int i=0;i<prefix;++i) {\n                auto [u,v]=edges[i];\n\
    \                g[u].push_back(v); g[v].push_back(u);\n            }\n      \
    \      for(int s=0;s<n;++s) {\n                std::vector<bool> seen(n,false);\n\
    \                std::queue<int> q;\n                q.push(s); seen[s]=true;\n\
    \                while(!q.empty()) {\n                    int v=q.front(); q.pop();\n\
    \                    for(int u:g[v]) if(!seen[u]) { seen[u]=true; q.push(u); }\n\
    \                }\n                assert(h.component_size(s,prefix)==std::count(seen.begin(),seen.end(),true));\n\
    \                for(int v=0;v<n;++v) {\n                    if(seen[v] && !first[s][v])\
    \ first[s][v]=prefix;\n                    assert((h.component(s,prefix)==h.component(v,prefix))==seen[v]);\n\
    \                }\n            }\n        }\n        for(int s=0;s<n;++s) for(int\
    \ v=0;v<n;++v)\n            assert(h.first_connected(s,v)==first[s][v]);\n   \
    \ }\n    Edges deep;\n    for(int i=1;i<100000;++i) deep.emplace_back(0,i);\n\
    \    UnionHistory h(100000,deep);\n    assert(h.first_connected(99999,99998)==99999);\n\
    \    assert(h.first_connected(0,0)==0);\n    assert(h.component_size(0,77777)==77778);\n\
    \    assert(h.component_size(99999,99998)==1);\n    bool rejected=false;\n   \
    \ try { h.component(0,-1); } catch(const std::out_of_range&) { rejected=true;\
    \ }\n    assert(rejected);\n}\n"
  code: "#include \"../daily/data-structure/UnionHistory.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <queue>\n#include <random>\n\nusing eez::daily::UnionHistory;\n\
    using Edges=std::vector<std::pair<int,int>>;\n\nint main() {\n    std::mt19937\
    \ rng(87281);\n    for(int t=0;t<1500;++t) {\n        const int n=rng()%13,m=n?rng()%25:0;\n\
    \        Edges edges(m);\n        for(auto& [a,b]:edges) { a=rng()%n; b=rng()%n;\
    \ }\n        UnionHistory h(n,edges);\n        std::vector<std::vector<std::optional<int>>>\
    \ first(\n            n,std::vector<std::optional<int>>(n));\n        for(int\
    \ prefix=0;prefix<=m;++prefix) {\n            std::vector<std::vector<int>> g(n);\n\
    \            for(int i=0;i<prefix;++i) {\n                auto [u,v]=edges[i];\n\
    \                g[u].push_back(v); g[v].push_back(u);\n            }\n      \
    \      for(int s=0;s<n;++s) {\n                std::vector<bool> seen(n,false);\n\
    \                std::queue<int> q;\n                q.push(s); seen[s]=true;\n\
    \                while(!q.empty()) {\n                    int v=q.front(); q.pop();\n\
    \                    for(int u:g[v]) if(!seen[u]) { seen[u]=true; q.push(u); }\n\
    \                }\n                assert(h.component_size(s,prefix)==std::count(seen.begin(),seen.end(),true));\n\
    \                for(int v=0;v<n;++v) {\n                    if(seen[v] && !first[s][v])\
    \ first[s][v]=prefix;\n                    assert((h.component(s,prefix)==h.component(v,prefix))==seen[v]);\n\
    \                }\n            }\n        }\n        for(int s=0;s<n;++s) for(int\
    \ v=0;v<n;++v)\n            assert(h.first_connected(s,v)==first[s][v]);\n   \
    \ }\n    Edges deep;\n    for(int i=1;i<100000;++i) deep.emplace_back(0,i);\n\
    \    UnionHistory h(100000,deep);\n    assert(h.first_connected(99999,99998)==99999);\n\
    \    assert(h.first_connected(0,0)==0);\n    assert(h.component_size(0,77777)==77778);\n\
    \    assert(h.component_size(99999,99998)==1);\n    bool rejected=false;\n   \
    \ try { h.component(0,-1); } catch(const std::out_of_range&) { rejected=true;\
    \ }\n    assert(rejected);\n}\n"
  dependsOn:
  - daily/data-structure/UnionHistory.hpp
  isVerificationFile: false
  path: tests/union_history.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/union_history.cpp
layout: document
redirect_from:
- /library/tests/union_history.cpp
- /library/tests/union_history.cpp.html
title: tests/union_history.cpp
---
