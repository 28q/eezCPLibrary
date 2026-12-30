---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/GallaiEdmonds.hpp
    title: "\u4E00\u822C\u30B0\u30E9\u30D5\u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\
      \u30B0\u30FB1\u9802\u70B9\u8FFD\u52A0/\u524A\u9664\u30FBGallai\u2013Edmonds\
      \ \u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/general_matching
    links:
    - https://judge.yosupo.jp/problem/general_matching
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/general_matching\"\n#line\
    \ 2 \"fast/graph/GallaiEdmonds.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/GallaiEdmonds.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Maximum-cardinality\
    \ matching, tight Tutte barrier and sensitivity to a\n// single missing or additional\
    \ vertex. Edges retain their input IDs.\nclass GallaiEdmonds {\npublic:\n    enum\
    \ class Region { D, A, C };\nprivate:\n    using List = std::vector<int>;\n  \
    \  using Edge = std::pair<int,int>;\n    struct Matching {\n        List mate,\
    \ id;\n        explicit Matching(int n) : mate(n, -1), id(n, -1) {}\n        void\
    \ pair(int a, int b, int e) {\n            mate[a] = b;\n            mate[b] =\
    \ a;\n            id[a] = id[b] = e;\n        }\n        List edges(int omit =\
    \ -1) const {\n            List ans;\n            for (int i = 0; i < int(mate.size());\
    \ ++i)\n                if (i < mate[i] && i != omit && mate[i] != omit)\n   \
    \                 ans.push_back(id[i]);\n            return ans;\n        }\n\
    \    };\n\n    int n_, size_ = 0, odd_ = 0;\n    Matching m_;\n    List pred_,\
    \ via_, part_;\n    std::vector<Region> kind_;\n\n    void check(int x) const\
    \ {\n        if (x < 0 || x >= n_) throw std::out_of_range(\"GallaiEdmonds: vertex\"\
    );\n    }\n\n    // Flip an even alternating path. Blossom contractions redirect\
    \ predecessor\n    // pointers so that starting at any outer vertex works without\
    \ expansion.\n    void uncover(Matching& m, int x) const {\n        int y = m.mate[x];\n\
    \        while (y >= 0) {\n            int v = pred_[y], next = m.mate[v];\n \
    \           m.pair(y, v, via_[y]);\n            y = next;\n        }\n       \
    \ m.mate[x] = m.id[x] = -1;\n    }\n\n    bool search(const std::vector<std::vector<Edge>>&\
    \ adj) {\n        List base(n_), root(n_, -1), queue;\n        std::iota(base.begin(),\
    \ base.end(), 0);\n        pred_.assign(n_, -1);\n        via_.assign(n_, -1);\n\
    \        auto outer = [&](int x, int r) {\n            root[x] = r;\n        \
    \    queue.push_back(x);\n        };\n        for (int i = 0; i < n_; ++i) if\
    \ (m_.mate[i] < 0) outer(i, i);\n\n        List marked(n_, -1);\n        int epoch\
    \ = 0;\n        auto meet = [&](int x, int y) {\n            ++epoch;\n      \
    \      for (int a = base[x];; a = base[pred_[m_.mate[a]]]) {\n               \
    \ marked[a] = epoch;\n                if (m_.mate[a] < 0) break;\n           \
    \ }\n            int b = base[y];\n            while (marked[b] != epoch) b =\
    \ base[pred_[m_.mate[b]]];\n            return b;\n        };\n        // Move\
    \ toward common base b. For a former inner vertex its even\n        // route uses\
    \ the edge x-child in the opposite arm of the cycle.\n        auto arm = [&](int\
    \ x, int child, int edge, int b) {\n            while (base[x] != b) {\n     \
    \           int y = m_.mate[x];\n                marked[base[x]] = marked[base[y]]\
    \ = epoch;\n                pred_[x] = child;\n                via_[x] = edge;\n\
    \                child = y;\n                edge = via_[y];\n               \
    \ x = pred_[y];\n            }\n        };\n\n        for (int h = 0; h < int(queue.size());\
    \ ++h) {\n            int x = queue[h];\n            for (auto [y,e] : adj[x])\
    \ {\n                if (base[x] == base[y] || m_.mate[x] == y) continue;\n  \
    \              if (root[y] < 0) {\n                    if (pred_[y] >= 0) continue;\
    \ // already inner\n                    pred_[y] = x;\n                    via_[y]\
    \ = e;\n                    outer(m_.mate[y], root[x]);\n                } else\
    \ if (root[x] != root[y]) {\n                    uncover(m_, x);\n           \
    \         uncover(m_, y);\n                    m_.pair(x, y, e);\n           \
    \         return true;\n                } else {\n                    int b =\
    \ meet(x,y);\n                    ++epoch;\n                    arm(x, y, e, b);\n\
    \                    arm(y, x, e, b);\n                    for (int i = 0; i <\
    \ n_; ++i) if (marked[base[i]] == epoch) {\n                        base[i] =\
    \ b;\n                        if (root[i] < 0) outer(i, root[x]);\n          \
    \          }\n                }\n            }\n        }\n\n        // Every\
    \ outer block is odd, and none touch an outer block or an\n        // unreached\
    \ vertex. The inner vertices form a tight barrier.\n        List index(n_, -1);\n\
    \        part_.assign(n_, -1);\n        kind_.assign(n_, Region::C);\n       \
    \ for (int x = 0; x < n_; ++x) {\n            if (root[x] >= 0) {\n          \
    \      kind_[x] = Region::D;\n                int& a = index[base[x]];\n     \
    \           if (a < 0) a = odd_++;\n                part_[x] = a;\n          \
    \  } else if (pred_[x] >= 0) kind_[x] = Region::A;\n        }\n        return\
    \ false;\n    }\n\npublic:\n    GallaiEdmonds(int n, const std::vector<Edge>&\
    \ edges) : n_(n), m_(std::max(0,n)) {\n        if (n < 0) throw std::invalid_argument(\"\
    GallaiEdmonds: vertex count\");\n        if (edges.size() > INT_MAX) throw std::length_error(\"\
    GallaiEdmonds: edges\");\n        std::vector<std::vector<Edge>> adj(n);\n   \
    \     for (int e = 0; e < int(edges.size()); ++e) {\n            auto [u,v] =\
    \ edges[e];\n            check(u);\n            check(v);\n            if (u ==\
    \ v) continue;\n            adj[u].emplace_back(v,e);\n            adj[v].emplace_back(u,e);\n\
    \            if (m_.mate[u] < 0 && m_.mate[v] < 0) {\n                m_.pair(u,v,e);\n\
    \                ++size_;\n            }\n        }\n        while (search(adj))\
    \ ++size_;\n    }\n\n    int size() const { return size_; }\n    List matching()\
    \ const { return m_.edges(); }\n    Region region(int v) const { check(v); return\
    \ kind_[v]; }\n    int odd_parts() const { return odd_; }\n    int odd_part(int\
    \ v) const { check(v); return part_[v]; }\n    List barrier() const {\n      \
    \  List out;\n        for (int v = 0; v < n_; ++v) if (kind_[v] == Region::A)\
    \ out.push_back(v);\n        return out;\n    }\n    int without(int v) const\
    \ { return size_ - (region(v) != Region::D); }\n    List matching_without(int\
    \ v) const {\n        if (region(v) != Region::D) return m_.edges(v);\n      \
    \  Matching copy = m_;\n        uncover(copy, v);\n        return copy.edges();\n\
    \    }\n    // Add one new vertex, with the given neighbors among original vertices.\n\
    \    int with_new_vertex(const List& neighbors) const {\n        bool can = false;\n\
    \        for (int v : neighbors) if (region(v) == Region::D) can = true;\n   \
    \     return size_ + can;\n    }\n};\n} // namespace eez::fast\n#line 3 \"verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp\"\
    \nint main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m;std::cin>>n>>m;\n\
    \ std::vector<std::pair<int,int>> e(m);for(auto& [u,v]:e)std::cin>>u>>v;\n eez::fast::GallaiEdmonds\
    \ d(n,e);std::cout<<d.size()<<'\\n';for(int id:d.matching())std::cout<<e[id].first<<'\
    \ '<<e[id].second<<'\\n';}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/general_matching\"\n#include\
    \ \"../../fast/graph/GallaiEdmonds.hpp\"\n#include <iostream>\n#include <vector>\n\
    int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m;std::cin>>n>>m;\n\
    \ std::vector<std::pair<int,int>> e(m);for(auto& [u,v]:e)std::cin>>u>>v;\n eez::fast::GallaiEdmonds\
    \ d(n,e);std::cout<<d.size()<<'\\n';for(int id:d.matching())std::cout<<e[id].first<<'\
    \ '<<e[id].second<<'\\n';}\n"
  dependsOn:
  - fast/graph/GallaiEdmonds.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp
---
