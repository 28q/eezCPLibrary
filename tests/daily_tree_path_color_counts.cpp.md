---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/TreePathColorCounts.hpp
    title: "\u8272\u3054\u3068\u306E\u6728\u306E\u30D1\u30B9\u6570 (TreePathColorCounts)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/TreePathColorCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathColorCounts.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// answer[c]:\
    \ count unoriented paths containing at least one vertex of color c.\ninline std::vector<long\
    \ long> tree_path_color_counts(\n    std::span<const int> color,std::span<const\
    \ std::pair<int,int>> edges,\n    int color_count,bool include_singletons = true)\
    \ {\n    if (color_count < 0) throw std::invalid_argument(\"negative number of\
    \ colors\");\n    if (color.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"tree path color counts size\");\n    const\
    \ int n = static_cast<int>(color.size());\n    for (int c : color) if (c < 0 ||\
    \ c >= color_count)\n        throw std::out_of_range(\"tree path color ID\");\n\
    \    std::vector<std::vector<int>> graph(n);\n    for (auto [u,v] : edges) {\n\
    \        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    tree path color endpoint\");\n        graph[u].push_back(v); graph[v].push_back(u);\n\
    \    }\n    auto pairs = [&](int s) { return 1LL*s*(static_cast<long long>(s)+(include_singletons\
    \ ? 1 : -1))/2; };\n    struct Frame {\n        int vertex,parent,size,before,before_child\
    \ = 0;\n        std::size_t next = 0;\n    };\n    std::vector<Frame> stack;\n\
    \    std::vector<int> blocked(color_count), touched;\n    std::vector<bool> used(n),\
    \ seen_color(color_count);\n    std::vector<long long> answer(color_count);\n\
    \    auto enter = [&](int u,int p) {\n        used[u] = true;\n        const int\
    \ c = color[u];\n        if (!seen_color[c]) { seen_color[c] = true; touched.push_back(c);\
    \ }\n        stack.push_back({u,p,1,blocked[c]});\n    };\n    for (int r = 0;\
    \ r < n; ++r) if (!used[r]) {\n        enter(r,-1);\n        int component = 0;\n\
    \        while (!stack.empty()) {\n            auto& f = stack.back();\n     \
    \       const int c = color[f.vertex];\n            if (f.next < graph[f.vertex].size())\
    \ {\n                const int v = graph[f.vertex][f.next++];\n              \
    \  if (v == f.parent) continue;\n                if (used[v]) throw std::invalid_argument(\"\
    expected a forest\");\n                f.before_child = blocked[c];\n        \
    \        enter(v,f.vertex);\n                continue;\n            }\n      \
    \      // From above f.vertex, its whole subtree is now blocked for color c.\n\
    \            const int size = f.size;\n            blocked[c] = f.before+size;\n\
    \            stack.pop_back();\n            if (stack.empty()) {\n           \
    \     component = size;\n            } else {\n                auto& p = stack.back();\n\
    \                const int pc = color[p.vertex];\n                // Only color-pc\
    \ subtrees first encountered within this child\n                // were newly\
    \ blocked; their complement is one surviving component.\n                answer[pc]\
    \ -= pairs(size-(blocked[pc]-p.before_child));\n                p.size += size;\n\
    \            }\n        }\n        for (int c : touched) {\n            answer[c]\
    \ += pairs(component)-pairs(component-blocked[c]);\n            blocked[c] = 0;\n\
    \            seen_color[c] = false;\n        }\n        touched.clear();\n   \
    \ }\n    return answer;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_tree_path_color_counts.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    using E=std::pair<int,int>;\n    using V=std::vector<long long>;\n  \
    \  assert((tree_path_color_counts({}, {},2)==V{0,0}));\n    std::mt19937 rng(369796);\n\
    \    for (int trial=0;trial<6000;++trial) {\n        const int n=rng()%39,k=1+rng()%17;\n\
    \        std::vector<int> colors(n);\n        std::vector<E> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int p=0;p<n;++p) {\n            colors[p]=rng()%k;\n   \
    \         if (p && rng()%4) {\n                int v=rng()%p;\n              \
    \  edges.emplace_back(p,v); g[p].push_back(v); g[v].push_back(p);\n          \
    \  }\n        }\n        V expected(k);\n        for (int s=0;s<n;++s) {\n   \
    \         std::vector<int> q{s}, mask(n,-1);\n            mask[s]=1<<colors[s];\n\
    \            for (std::size_t i=0;i<q.size();++i) for (int v:g[q[i]]) if (mask[v]<0)\
    \ {\n                mask[v]=mask[q[i]]|(1<<colors[v]); q.push_back(v);\n    \
    \        }\n            for (int t=s+1;t<n;++t) if (mask[t]>=0)\n            \
    \    for (int c=0;c<k;++c) expected[c]+=mask[t]>>c&1;\n        }\n        assert(tree_path_color_counts(colors,edges,k,false)==expected);\n\
    \        for (int c:colors) ++expected[c];\n        assert(tree_path_color_counts(colors,edges,k,true)==expected);\n\
    \    }\n    assert((tree_path_color_counts(std::vector{0,1,0},std::vector<E>{\
    \ {0,1},{1,2} },3)==V{5,4,0}));\n    assert((tree_path_color_counts(std::vector{0},{},1)==V{1}));\n\
    \    assert((tree_path_color_counts(std::vector{0,1},std::vector<E>{ {0,1} },2)==V{2,2}));\n\
    \    assert((tree_path_color_counts(std::vector{0,1,2,3,4},std::vector<E>{ {0,1},{1,2},{2,3},{2,4}\
    \ },5)\n           ==V{5,8,10,5,5}));\n    assert((tree_path_color_counts(std::vector{1,6,1,4,3,0,6,4},\n\
    \            std::vector<E>{ {2,0},{0,1},{1,6},{3,4},{4,5},{5,7},{6,7} },8)\n\
    \           ==V{18,15,0,14,23,0,23,0}));\n    constexpr int n=200000;\n    std::vector<int>\
    \ colors(n);\n    std::vector<E> line;\n    for (int v=0;v<n;++v) {\n        colors[v]=v;\n\
    \        if (v) line.emplace_back(v-1,v);\n    }\n    const auto a=tree_path_color_counts(colors,line,n);\n\
    \    for(int v=0;v<n;++v) assert(a[v]==1LL*(v+1)*(n-v));\n    std::fill(colors.begin(),colors.end(),0);\n\
    \    assert(tree_path_color_counts(colors,line,1)[0]==1LL*n*(n+1)/2);\n    try\
    \ {\n        (void)tree_path_color_counts(std::vector{0,1},std::vector<E>{ {0,1},{1,0}\
    \ },2);\n        assert(false);\n    } catch (const std::invalid_argument&) {}\n\
    }\n"
  code: "#include \"../daily/tree/TreePathColorCounts.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    using E=std::pair<int,int>;\n\
    \    using V=std::vector<long long>;\n    assert((tree_path_color_counts({}, {},2)==V{0,0}));\n\
    \    std::mt19937 rng(369796);\n    for (int trial=0;trial<6000;++trial) {\n \
    \       const int n=rng()%39,k=1+rng()%17;\n        std::vector<int> colors(n);\n\
    \        std::vector<E> edges;\n        std::vector<std::vector<int>> g(n);\n\
    \        for (int p=0;p<n;++p) {\n            colors[p]=rng()%k;\n           \
    \ if (p && rng()%4) {\n                int v=rng()%p;\n                edges.emplace_back(p,v);\
    \ g[p].push_back(v); g[v].push_back(p);\n            }\n        }\n        V expected(k);\n\
    \        for (int s=0;s<n;++s) {\n            std::vector<int> q{s}, mask(n,-1);\n\
    \            mask[s]=1<<colors[s];\n            for (std::size_t i=0;i<q.size();++i)\
    \ for (int v:g[q[i]]) if (mask[v]<0) {\n                mask[v]=mask[q[i]]|(1<<colors[v]);\
    \ q.push_back(v);\n            }\n            for (int t=s+1;t<n;++t) if (mask[t]>=0)\n\
    \                for (int c=0;c<k;++c) expected[c]+=mask[t]>>c&1;\n        }\n\
    \        assert(tree_path_color_counts(colors,edges,k,false)==expected);\n   \
    \     for (int c:colors) ++expected[c];\n        assert(tree_path_color_counts(colors,edges,k,true)==expected);\n\
    \    }\n    assert((tree_path_color_counts(std::vector{0,1,0},std::vector<E>{\
    \ {0,1},{1,2} },3)==V{5,4,0}));\n    assert((tree_path_color_counts(std::vector{0},{},1)==V{1}));\n\
    \    assert((tree_path_color_counts(std::vector{0,1},std::vector<E>{ {0,1} },2)==V{2,2}));\n\
    \    assert((tree_path_color_counts(std::vector{0,1,2,3,4},std::vector<E>{ {0,1},{1,2},{2,3},{2,4}\
    \ },5)\n           ==V{5,8,10,5,5}));\n    assert((tree_path_color_counts(std::vector{1,6,1,4,3,0,6,4},\n\
    \            std::vector<E>{ {2,0},{0,1},{1,6},{3,4},{4,5},{5,7},{6,7} },8)\n\
    \           ==V{18,15,0,14,23,0,23,0}));\n    constexpr int n=200000;\n    std::vector<int>\
    \ colors(n);\n    std::vector<E> line;\n    for (int v=0;v<n;++v) {\n        colors[v]=v;\n\
    \        if (v) line.emplace_back(v-1,v);\n    }\n    const auto a=tree_path_color_counts(colors,line,n);\n\
    \    for(int v=0;v<n;++v) assert(a[v]==1LL*(v+1)*(n-v));\n    std::fill(colors.begin(),colors.end(),0);\n\
    \    assert(tree_path_color_counts(colors,line,1)[0]==1LL*n*(n+1)/2);\n    try\
    \ {\n        (void)tree_path_color_counts(std::vector{0,1},std::vector<E>{ {0,1},{1,0}\
    \ },2);\n        assert(false);\n    } catch (const std::invalid_argument&) {}\n\
    }\n"
  dependsOn:
  - daily/tree/TreePathColorCounts.hpp
  isVerificationFile: false
  path: tests/daily_tree_path_color_counts.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_tree_path_color_counts.cpp
layout: document
redirect_from:
- /library/tests/daily_tree_path_color_counts.cpp
- /library/tests/daily_tree_path_color_counts.cpp.html
title: tests/daily_tree_path_color_counts.cpp
---
