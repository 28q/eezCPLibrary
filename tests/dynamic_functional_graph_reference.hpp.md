---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/dynamic_functional_graph_fold.cpp
    title: benchmarks/dynamic_functional_graph_fold.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_functional_graph_fold.cpp
    title: tests/fast_dynamic_functional_graph_fold.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DynamicFunctionalGraph.hpp
  bundledCode: "#line 2 \"tests/dynamic_functional_graph_reference.hpp\"\n// Frozen\
    \ pre-refactor topology implementation, used only by compatibility tests and benchmarks.\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::dynamic_functional_reference\
    \ {\n\nstruct DynamicFunctionalOrbit { int entry,tail_length,cycle_length; };\n\
    \nclass DynamicFunctionalGraph {\n    struct Node { int child[2]{},parent = 0,size\
    \ = 1; };\n    std::vector<Node> node;\n    std::vector<int> extra, successor;\
    \ // internal IDs start at 1; zero is absent.\n\n    static std::size_t checked(std::size_t\
    \ n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"functional graph too large\");\n      \
    \  return n+1;\n    }\n    int index(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= successor.size())\n            throw std::out_of_range(\"dynamic functional\
    \ graph vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        node[x].size\
    \ = 1+node[node[x].child[0]].size+node[node[x].child[1]].size;\n    }\n    void\
    \ rotate(int x) {\n        const int p = node[x].parent,g = node[p].parent,d =\
    \ node[p].child[1] == x;\n        const int b = node[x].child[1-d];\n        if\
    \ (!aux_root(p)) node[g].child[node[g].child[1] == p] = x;\n        node[x].parent\
    \ = g;\n        node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d]\
    \ = b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n\
    \    void splay(int x) {\n        while (!aux_root(x)) {\n            const int\
    \ p = node[x].parent,g = node[p].parent;\n            if (!aux_root(p)) {\n  \
    \              const bool zigzig = (node[p].child[1] == x) == (node[g].child[1]\
    \ == p);\n                rotate(zigzig ? p : x);\n            }\n           \
    \ rotate(x);\n        }\n    }\n    int access(int x) {\n        int last = 0;\n\
    \        for (int y = x; y; y = node[y].parent) {\n            splay(y);\n   \
    \         node[y].child[1] = last;\n            if (last) node[last].parent =\
    \ y;\n            pull(y); last = y;\n        }\n        splay(x);\n        return\
    \ last;\n    }\n    int select(int x,int k) {\n        for (;;) {\n          \
    \  const int l = node[x].child[0], m = node[l].size;\n            if (k < m) x\
    \ = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1]; }\n    \
    \        else { splay(x); return x; }\n        }\n    }\n    int root(int x) {\
    \ access(x); return select(x,0); }\n    int depth(int x) const { return node[node[x].child[0]].size;\
    \ } // after access(x)\n    void link_root(int x,int y) { access(x); node[x].parent\
    \ = y; }\n    void cut_parent(int x) {\n        access(x);\n        node[node[x].child[0]].parent\
    \ = 0;\n        node[x].child[0] = 0;\n        pull(x);\n    }\n    void attach(int\
    \ x,int y) {\n        if (root(y) == x) extra[x] = y;\n        else link_root(x,y);\n\
    \    }\n\npublic:\n    explicit DynamicFunctionalGraph(std::span<const int> next)\n\
    \        : node(checked(next.size())),extra(node.size()),successor(next.begin(),next.end())\
    \ {\n        node[0].size = 0;\n        for (int v : next) index(v);\n       \
    \ for (std::size_t u = 0; u < next.size(); ++u) attach(static_cast<int>(u)+1,index(next[u]));\n\
    \    }\n    int size() const { return static_cast<int>(successor.size()); }\n\
    \    int next(int u) const { return successor[index(u)-1]; }\n    void set_next(int\
    \ u,int v) {\n        const int x = index(u), y = index(v);\n        if (successor[u]\
    \ == v) return;\n        const int r = root(x), cycle_head = extra[r];\n     \
    \   if (x == r) {\n            extra[r] = 0;\n        } else {\n            cut_parent(x);\n\
    \            if (root(cycle_head) == x) {\n                // The cut opened the\
    \ old cycle. Its omitted edge is now a tree edge.\n                extra[r] =\
    \ 0;\n                link_root(r,cycle_head);\n            }\n        }\n   \
    \     attach(x,y);\n        successor[u] = v;\n    }\n    int jump(int v,std::uint64_t\
    \ steps) {\n        const int x = index(v);\n        access(x);\n        const\
    \ int d = depth(x);\n        if (steps <= static_cast<std::uint64_t>(d)) return\
    \ select(x,d-static_cast<int>(steps))-1;\n        const int r = select(x,0), h\
    \ = extra[r];\n        access(h);\n        const int cycle = depth(h)+1;\n   \
    \     const int step = static_cast<int>((steps-static_cast<std::uint64_t>(d))%cycle);\n\
    \        return (step ? select(h,cycle-step) : r)-1;\n    }\n    DynamicFunctionalOrbit\
    \ orbit(int v) {\n        const int x = index(v), h = extra[root(x)];\n      \
    \  access(x);\n        const int d = depth(x);\n        const int entry = access(h);\n\
    \        const int cycle = depth(h)+1;\n        access(entry);\n        return\
    \ {entry-1,d-depth(entry),cycle};\n    }\n};\n\n} // namespace eez::dynamic_functional_reference\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DynamicFunctionalGraph.hpp\n\
    // Frozen pre-refactor topology implementation, used only by compatibility tests\
    \ and benchmarks.\n// https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::dynamic_functional_reference\
    \ {\n\nstruct DynamicFunctionalOrbit { int entry,tail_length,cycle_length; };\n\
    \nclass DynamicFunctionalGraph {\n    struct Node { int child[2]{},parent = 0,size\
    \ = 1; };\n    std::vector<Node> node;\n    std::vector<int> extra, successor;\
    \ // internal IDs start at 1; zero is absent.\n\n    static std::size_t checked(std::size_t\
    \ n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"functional graph too large\");\n      \
    \  return n+1;\n    }\n    int index(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= successor.size())\n            throw std::out_of_range(\"dynamic functional\
    \ graph vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        node[x].size\
    \ = 1+node[node[x].child[0]].size+node[node[x].child[1]].size;\n    }\n    void\
    \ rotate(int x) {\n        const int p = node[x].parent,g = node[p].parent,d =\
    \ node[p].child[1] == x;\n        const int b = node[x].child[1-d];\n        if\
    \ (!aux_root(p)) node[g].child[node[g].child[1] == p] = x;\n        node[x].parent\
    \ = g;\n        node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d]\
    \ = b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n\
    \    void splay(int x) {\n        while (!aux_root(x)) {\n            const int\
    \ p = node[x].parent,g = node[p].parent;\n            if (!aux_root(p)) {\n  \
    \              const bool zigzig = (node[p].child[1] == x) == (node[g].child[1]\
    \ == p);\n                rotate(zigzig ? p : x);\n            }\n           \
    \ rotate(x);\n        }\n    }\n    int access(int x) {\n        int last = 0;\n\
    \        for (int y = x; y; y = node[y].parent) {\n            splay(y);\n   \
    \         node[y].child[1] = last;\n            if (last) node[last].parent =\
    \ y;\n            pull(y); last = y;\n        }\n        splay(x);\n        return\
    \ last;\n    }\n    int select(int x,int k) {\n        for (;;) {\n          \
    \  const int l = node[x].child[0], m = node[l].size;\n            if (k < m) x\
    \ = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1]; }\n    \
    \        else { splay(x); return x; }\n        }\n    }\n    int root(int x) {\
    \ access(x); return select(x,0); }\n    int depth(int x) const { return node[node[x].child[0]].size;\
    \ } // after access(x)\n    void link_root(int x,int y) { access(x); node[x].parent\
    \ = y; }\n    void cut_parent(int x) {\n        access(x);\n        node[node[x].child[0]].parent\
    \ = 0;\n        node[x].child[0] = 0;\n        pull(x);\n    }\n    void attach(int\
    \ x,int y) {\n        if (root(y) == x) extra[x] = y;\n        else link_root(x,y);\n\
    \    }\n\npublic:\n    explicit DynamicFunctionalGraph(std::span<const int> next)\n\
    \        : node(checked(next.size())),extra(node.size()),successor(next.begin(),next.end())\
    \ {\n        node[0].size = 0;\n        for (int v : next) index(v);\n       \
    \ for (std::size_t u = 0; u < next.size(); ++u) attach(static_cast<int>(u)+1,index(next[u]));\n\
    \    }\n    int size() const { return static_cast<int>(successor.size()); }\n\
    \    int next(int u) const { return successor[index(u)-1]; }\n    void set_next(int\
    \ u,int v) {\n        const int x = index(u), y = index(v);\n        if (successor[u]\
    \ == v) return;\n        const int r = root(x), cycle_head = extra[r];\n     \
    \   if (x == r) {\n            extra[r] = 0;\n        } else {\n            cut_parent(x);\n\
    \            if (root(cycle_head) == x) {\n                // The cut opened the\
    \ old cycle. Its omitted edge is now a tree edge.\n                extra[r] =\
    \ 0;\n                link_root(r,cycle_head);\n            }\n        }\n   \
    \     attach(x,y);\n        successor[u] = v;\n    }\n    int jump(int v,std::uint64_t\
    \ steps) {\n        const int x = index(v);\n        access(x);\n        const\
    \ int d = depth(x);\n        if (steps <= static_cast<std::uint64_t>(d)) return\
    \ select(x,d-static_cast<int>(steps))-1;\n        const int r = select(x,0), h\
    \ = extra[r];\n        access(h);\n        const int cycle = depth(h)+1;\n   \
    \     const int step = static_cast<int>((steps-static_cast<std::uint64_t>(d))%cycle);\n\
    \        return (step ? select(h,cycle-step) : r)-1;\n    }\n    DynamicFunctionalOrbit\
    \ orbit(int v) {\n        const int x = index(v), h = extra[root(x)];\n      \
    \  access(x);\n        const int d = depth(x);\n        const int entry = access(h);\n\
    \        const int cycle = depth(h)+1;\n        access(entry);\n        return\
    \ {entry-1,d-depth(entry),cycle};\n    }\n};\n\n} // namespace eez::dynamic_functional_reference\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/dynamic_functional_graph_reference.hpp
  requiredBy:
  - tests/fast_dynamic_functional_graph_fold.cpp
  - benchmarks/dynamic_functional_graph_fold.cpp
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/dynamic_functional_graph_reference.hpp
layout: document
redirect_from:
- /library/tests/dynamic_functional_graph_reference.hpp
- /library/tests/dynamic_functional_graph_reference.hpp.html
title: tests/dynamic_functional_graph_reference.hpp
---
