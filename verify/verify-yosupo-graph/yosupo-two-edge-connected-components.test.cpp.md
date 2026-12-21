---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/IncrementalBridgeForest.hpp
    title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u6A4B\u30FB\u4E8C\u8FBA\
      \u9023\u7D50\u6210\u5206 (IncrementalBridgeForest)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/two_edge_connected_components
    links:
    - https://judge.yosupo.jp/problem/two_edge_connected_components
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-two-edge-connected-components.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/two_edge_connected_components\"\
    \n#line 2 \"daily/graph/IncrementalBridgeForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBridgeForest.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Bridges under edge insertions\
    \ in an undirected multigraph.\nclass IncrementalBridgeForest {\n    // Separate\
    \ DSUs: ordinary connectivity never depends on forest orientation.\n    std::vector<int>\
    \ cc,ecc,anchor,parent,parent_edge,retired,path_a,path_b;\n    std::vector<std::uint64_t>\
    \ seen;\n    std::vector<bool> bridge;\n    std::uint64_t epoch=0;\n    int active=0;\n\
    \n    static std::size_t checked_size(int n) {\n        if(n<0) throw std::invalid_argument(\"\
    negative bridge forest size\");\n        return std::size_t(n);\n    }\n    void\
    \ check(int u) const {\n        if(u<0 || u>=int(cc.size())) throw std::out_of_range(\"\
    invalid vertex\");\n    }\n    static int find(std::vector<int>& rep,int u) {\n\
    \        int root=u;\n        while(rep[root]>=0) root=rep[root];\n        while(u!=root)\
    \ {\n            int p=rep[u];\n            rep[u]=root;\n            u=p;\n \
    \       }\n        return root;\n    }\n    static int unite(std::vector<int>&\
    \ rep,int a,int b) {\n        if(a==b) return a;\n        if(rep[a]>rep[b]) std::swap(a,b);\n\
    \        rep[a]+=rep[b];\n        rep[b]=a;\n        return a;\n    }\n    int\
    \ block(int v) {\n        return v==-1 ? -1 : anchor[find(ecc,v)];\n    }\n  \
    \  // Reverse both vertex and edge links on the path up the smaller forest.\n\
    \    void reroot(int v) {\n        int child=-1,child_edge=-1;\n        while(v!=-1)\
    \ {\n            const int above=block(parent[v]),edge=parent_edge[v];\n     \
    \       parent[v]=child;\n            parent_edge[v]=child_edge;\n           \
    \ child=v;\n            child_edge=edge;\n            v=above;\n        }\n  \
    \  }\n    void contract(int a,int b) {\n        ++epoch; // at most INT_MAX successful\
    \ edge insertions\n        path_a.clear(); path_b.clear();\n        int lca=-1;\n\
    \        auto step=[&](int& v,std::vector<int>& path) {\n            if(v==-1)\
    \ return false;\n            v=block(v);\n            path.push_back(v);\n   \
    \         if(seen[v]==epoch) {lca=v;return true;}\n            seen[v]=epoch;\n\
    \            v=parent[v];\n            return false;\n        };\n        while(!step(a,path_a)\
    \ && !step(b,path_b)) {}\n        int root=find(ecc,lca);\n        auto erase_path=[&](const\
    \ std::vector<int>& path) {\n            for(int v:path) {\n                if(v==lca)\
    \ break;\n                int id=parent_edge[v];\n                assert(id>=0\
    \ && bridge[id]);\n                bridge[id]=false;\n                --active;\n\
    \                retired.push_back(id);\n                root=unite(ecc,root,find(ecc,v));\n\
    \            }\n        };\n        erase_path(path_a);\n        erase_path(path_b);\n\
    \        // The DSU root is chosen by size; the physical forest node stays LCA.\n\
    \        anchor[root]=lca;\n    }\n\npublic:\n    explicit IncrementalBridgeForest(int\
    \ n)\n        : cc(checked_size(n),-1),ecc(cc.size(),-1),anchor(cc.size()),\n\
    \          parent(cc.size(),-1),parent_edge(cc.size(),-1),seen(cc.size()) {\n\
    \        std::iota(anchor.begin(),anchor.end(),0);\n    }\n    int connected_component(int\
    \ v) { check(v); return find(cc,v); }\n    int two_edge_component(int v) { check(v);\
    \ return block(v); }\n    bool connected(int u,int v) { return connected_component(u)==connected_component(v);\
    \ }\n    bool two_edge_connected(int u,int v) { return two_edge_component(u)==two_edge_component(v);\
    \ }\n    int bridge_count() const { return active; }\n    bool is_bridge(int id)\
    \ const { return bridge.at(id); }\n\n    // Retired IDs from the latest successful\
    \ add_edge, in unspecified order.\n    std::span<const int> last_retired() const\
    \ { return retired; }\n\n    int add_edge(int u,int v) {\n        check(u); check(v);\n\
    \        if(bridge.size()>=std::size_t(std::numeric_limits<int>::max()))\n   \
    \         throw std::length_error(\"too many bridge forest edges\");\n       \
    \ const int id=int(bridge.size());\n        bridge.push_back(false);\n       \
    \ retired.clear();\n        int a=block(u),b=block(v);\n        if(a==b) return\
    \ id;\n        int ca=find(cc,a),cb=find(cc,b);\n        if(ca==cb) contract(a,b);\n\
    \        else {\n            if(cc[ca]<cc[cb]) { std::swap(a,b); std::swap(ca,cb);\
    \ }\n            reroot(a);\n            parent[a]=b;\n            parent_edge[a]=id;\n\
    \            unite(cc,ca,cb);\n            bridge[id]=true;\n            ++active;\n\
    \        }\n        return id;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 3 \"verify/verify-yosupo-graph/yosupo-two-edge-connected-components.test.cpp\"\
    \n\n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n\
    \    eez::daily::IncrementalBridgeForest graph(n);\n    for(int i=0;i<m;++i) {\n\
    \        int a,b;\n        std::cin>>a>>b;\n        graph.add_edge(a,b);\n   \
    \ }\n    std::vector<std::vector<int>> groups(n);\n    int count=0;\n    for(int\
    \ v=0;v<n;++v) {\n        auto& g=groups[graph.two_edge_component(v)];\n     \
    \   if(g.empty()) ++count;\n        g.push_back(v);\n    }\n    std::cout<<count<<'\\\
    n';\n    for(const auto& g:groups) if(!g.empty()) {\n        std::cout<<g.size();\n\
    \        for(int v:g) std::cout<<' '<<v;\n        std::cout<<'\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/two_edge_connected_components\"\
    \n#include \"../../daily/graph/IncrementalBridgeForest.hpp\"\n\n#include <iostream>\n\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n    eez::daily::IncrementalBridgeForest\
    \ graph(n);\n    for(int i=0;i<m;++i) {\n        int a,b;\n        std::cin>>a>>b;\n\
    \        graph.add_edge(a,b);\n    }\n    std::vector<std::vector<int>> groups(n);\n\
    \    int count=0;\n    for(int v=0;v<n;++v) {\n        auto& g=groups[graph.two_edge_component(v)];\n\
    \        if(g.empty()) ++count;\n        g.push_back(v);\n    }\n    std::cout<<count<<'\\\
    n';\n    for(const auto& g:groups) if(!g.empty()) {\n        std::cout<<g.size();\n\
    \        for(int v:g) std::cout<<' '<<v;\n        std::cout<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/graph/IncrementalBridgeForest.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-two-edge-connected-components.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-two-edge-connected-components.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-two-edge-connected-components.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-two-edge-connected-components.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-two-edge-connected-components.test.cpp
---
