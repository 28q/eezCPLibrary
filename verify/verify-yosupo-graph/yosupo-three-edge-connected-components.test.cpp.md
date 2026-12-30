---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/EdgeCutIndex.hpp
    title: "\u9AD8\u30052\u8FBA\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027\u30FB\u4E09\
      \u8FBA\u9023\u7D50\u6210\u5206"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/three_edge_connected_components
    links:
    - https://judge.yosupo.jp/problem/three_edge_connected_components
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-three-edge-connected-components.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/three_edge_connected_components\"\
    \n#line 2 \"fast/graph/EdgeCutIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/EdgeCutIndex.hpp.html\n\
    #include <climits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Static undirected multigraph.\
    \ A nonempty signature consists of the fundamental\n// cycles through an edge.\
    \ The algorithm compares these sets exactly, without hashing.\nclass EdgeCutIndex\
    \ {\n    struct DSU {\n        std::vector<int> p;\n        explicit DSU(int n)\
    \ : p(n,-1) {}\n        int find(int v) { return p[v] < 0 ? v : p[v] = find(p[v]);\
    \ }\n        int unite(int x, int y) {\n            x = find(x);\n           \
    \ y = find(y);\n            if (x == y) return x;\n            if (p[x] > p[y])\
    \ std::swap(x,y);\n            p[x] += p[y];\n            p[y] = x;\n        \
    \    return x;\n        }\n    };\n    std::vector<int> tin_, out_, root_, label_,\
    \ child_, key_;\n    std::vector<std::vector<int>> classes_;\n    int parts_ =\
    \ 0, groups_ = 0;\n\n    void vertex(int v) const {\n        if (v < 0 || v >=\
    \ int(tin_.size())) throw std::out_of_range(\"EdgeCutIndex vertex\");\n    }\n\
    \    void edge(int e) const {\n        if (e < 0 || e >= int(key_.size())) throw\
    \ std::out_of_range(\"EdgeCutIndex edge\");\n    }\n    bool inside(int v, int\
    \ u) const { return tin_[v] <= tin_[u] && tin_[u] < out_[v]; }\n    bool crosses(int\
    \ u, int v, int e) const {\n        int x = child_[e];\n        return x >= 0\
    \ && (inside(x,u) != inside(x,v));\n    }\n\npublic:\n    EdgeCutIndex(int n,\
    \ const std::vector<std::pair<int,int>>& edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    EdgeCutIndex size\");\n        if (edges.size() >= INT_MAX) throw std::length_error(\"\
    EdgeCutIndex edges\");\n        int m = int(edges.size());\n        tin_.assign(n,-1);\n\
    \        out_.resize(n);\n        root_.resize(n);\n        child_.assign(m,-1);\n\
    \        key_.resize(m);\n        std::iota(key_.begin(),key_.end(),0);\n    \
    \    std::vector<int> par(n), up(n,-1), order, card(n), singleton(n), top(n,-1);\n\
    \        order.reserve(n);\n        {\n            std::vector<std::vector<int>>\
    \ adj(n), down(n);\n            for (int e=0; e<m; ++e) {\n                auto\
    \ [u,v] = edges[e];\n                vertex(u);\n                vertex(v);\n\
    \                if (u != v) {\n                    adj[u].push_back(e);\n   \
    \                 adj[v].push_back(e);\n                }\n            }\n   \
    \         // DFS differences: each back edge covers its path up to but not\n \
    \           // including its upper endpoint. XOR is used ONLY on singleton sets.\n\
    \            std::vector<int> stack, cursor(n);\n            for (int r=0; r<n;\
    \ ++r) if (tin_[r] < 0) {\n                ++parts_;\n                par[r] =\
    \ root_[r] = r;\n                tin_[r] = int(order.size());\n              \
    \  order.push_back(r);\n                stack.push_back(r);\n                while\
    \ (!stack.empty()) {\n                    int v = stack.back();\n            \
    \        if (cursor[v] == int(adj[v].size())) {\n                        out_[v]\
    \ = int(order.size());\n                        if (v != r) {\n              \
    \              card[par[v]] += card[v];\n                            singleton[par[v]]\
    \ ^= singleton[v];\n                        }\n                        stack.pop_back();\n\
    \                        continue;\n                    }\n                  \
    \  int e = adj[v][cursor[v]++];\n                    if (e == up[v]) continue;\n\
    \                    int w = edges[e].first ^ edges[e].second ^ v;\n         \
    \           if (tin_[w] < 0) {\n                        par[w] = v;\n        \
    \                up[w] = e;\n                        child_[e] = w;\n        \
    \                root_[w] = r;\n                        tin_[w] = int(order.size());\n\
    \                        order.push_back(w);\n                        stack.push_back(w);\n\
    \                    } else if (tin_[w] < tin_[v]) {\n                       \
    \ down[w].push_back(v);\n                        ++card[v];\n                \
    \        --card[w];\n                        singleton[v] ^= e;\n            \
    \            singleton[w] ^= e;\n                    }\n                }\n  \
    \          }\n            // Paint from deepest upper endpoints first. Each child\
    \ edge is\n            // painted once; the DSU skips runs already painted on\
    \ the way up.\n            DSU skip(n);\n            std::vector<int> next(n);\n\
    \            std::iota(next.begin(),next.end(),0);\n            for (int i=n-1;\
    \ i>=0; --i) {\n                int u = order[i];\n                for (int x\
    \ : down[u]) {\n                    int v = next[skip.find(x)];\n            \
    \        while (tin_[v] > i) {\n                        top[v] = i;\n        \
    \                int w = next[skip.find(par[v])];\n                        next[skip.unite(v,w)]\
    \ = w;\n                        v = w;\n                    }\n              \
    \  }\n            }\n        }\n\n        std::vector<int> head(m+1,-1), prev(n,-1),\
    \ bottom(m,-1);\n        for (int v : order) if (up[v] >= 0) {\n            int\
    \ e = up[v], c = card[v];\n            if (!c) key_[e] = -1;\n            else\
    \ if (c == 1) key_[e] = singleton[v];\n            else {\n                //\
    \ For the nearest ancestor w with equal cardinality, containment\n           \
    \     // S(v) subset S(w) is equivalent to top[v] < tin[w].\n                int&\
    \ w = head[c];\n                while (w >= 0 && !inside(w,v)) w = prev[w];\n\
    \                if (w >= 0 && top[v] < tin_[w]) key_[e] = key_[up[w]];\n    \
    \            bottom[key_[e]] = v;\n                prev[v] = w;\n            \
    \    w = v;\n            }\n        }\n        // Repeated tree edges of one class\
    \ are nested. Identify only the outer\n        // endpoints, NOT the interior\
    \ vertices of the chain between them.\n        DSU uf(n);\n        for (int e=0;\
    \ e<m; ++e) if (bottom[e] >= 0)\n            uf.unite(par[child_[e]],bottom[e]);\n\
    \        label_.resize(n);\n        std::vector<int> id(n,-1);\n        for (int\
    \ v=0; v<n; ++v) {\n            int& x = id[uf.find(v)];\n            if (x <\
    \ 0) x = groups_++;\n            label_[v] = x;\n        }\n\n        std::vector<int>\
    \ count(m), pos(m,-1);\n        for (int k : key_) if (k >= 0) ++count[k];\n \
    \       for (int e=0; e<m; ++e) {\n            int k = key_[e];\n            if\
    \ (k < 0 || count[k] < 2) continue;\n            if (pos[k] < 0) {\n         \
    \       pos[k] = int(classes_.size());\n                classes_.emplace_back();\n\
    \            }\n            classes_[pos[k]].push_back(e);\n        }\n    }\n\
    \n    int component_count() const { return groups_; }\n    int component(int v)\
    \ const { vertex(v); return label_[v]; }\n    const std::vector<std::vector<int>>&\
    \ cut_classes() const { return classes_; }\n\n    bool bridge(int e) const { edge(e);\
    \ return key_[e] < 0; }\n    bool cut_pair(int e, int f) const {\n        edge(e);\n\
    \        edge(f);\n        return e != f && key_[e] >= 0 && key_[e] == key_[f];\n\
    \    }\n    bool connected(int u, int v) const {\n        vertex(u);\n       \
    \ vertex(v);\n        return root_[u] == root_[v];\n    }\n    // Same ID twice\
    \ deletes only that edge.\n    int parts_after(int e, int f) const {\n       \
    \ edge(e);\n        edge(f);\n        return parts_+int(bridge(e))+int(e != f\
    \ && bridge(f))+int(cut_pair(e,f));\n    }\n    bool connected_after(int u, int\
    \ v, int e, int f) const {\n        edge(e);\n        edge(f);\n        if (!connected(u,v))\
    \ return false;\n        bool x = crosses(u,v,e), y = crosses(u,v,f);\n      \
    \  return !(x && bridge(e)) && !(y && bridge(f)) && !(x != y && cut_pair(e,f));\n\
    \    }\n};\n\n} // namespace eez::fast\n#line 3 \"verify/verify-yosupo-graph/yosupo-three-edge-connected-components.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,m;if(!(std::cin>>n>>m))return 0;\n std::vector<std::pair<int,int>> e(m);for(auto&\
    \ [u,v]:e)std::cin>>u>>v;\n eez::fast::EdgeCutIndex f(n,e);\n std::vector<std::vector<int>>\
    \ g(f.component_count());for(int i=0;i<n;++i)g[f.component(i)].push_back(i);\n\
    \ std::cout<<g.size()<<'\\n';for(auto& v:g){std::cout<<v.size();for(int i:v)std::cout<<'\
    \ '<<i;std::cout<<'\\n';}\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/three_edge_connected_components\"\
    \n#include \"../../fast/graph/EdgeCutIndex.hpp\"\n#include <iostream>\nint main(){\n\
    \ std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n>>m))return\
    \ 0;\n std::vector<std::pair<int,int>> e(m);for(auto& [u,v]:e)std::cin>>u>>v;\n\
    \ eez::fast::EdgeCutIndex f(n,e);\n std::vector<std::vector<int>> g(f.component_count());for(int\
    \ i=0;i<n;++i)g[f.component(i)].push_back(i);\n std::cout<<g.size()<<'\\n';for(auto&\
    \ v:g){std::cout<<v.size();for(int i:v)std::cout<<' '<<i;std::cout<<'\\n';}\n\
    }\n"
  dependsOn:
  - fast/graph/EdgeCutIndex.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-three-edge-connected-components.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-three-edge-connected-components.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-three-edge-connected-components.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-three-edge-connected-components.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-three-edge-connected-components.test.cpp
---
