---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/ConditionalTreeCycleLength.hpp
    title: "\u6728\u3078\u306E\u4E00\u69D8\u8FBA\u8FFD\u52A0\u3067\u6307\u5B9A\u4E8C\
      \u9802\u70B9\u3092\u542B\u3080\u6761\u4EF6\u4ED8\u304D\u9589\u8DEF\u9577\u671F\
      \u5F85\u5024"
  - icon: ':warning:'
    path: daily/algorithm/FarthestTourAfterStationExclusions.hpp
    title: "\u6728\u3067\u6307\u5B9A\u9802\u70B9\u96C6\u5408\u3092\u9664\u5916\u3057\
      \u305F\u6700\u9060\u9802\u70B9\u8DDD\u96E2\u30AF\u30A8\u30EA"
  - icon: ':warning:'
    path: daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp
    title: "\u8449\u8FFD\u52A0\u306E\u5404\u6642\u70B9\u3067\u6728\u304C\u4E8C\u91CD\
      \u5FC3\u3092\u6301\u3064\u305F\u3081\u306B\u5FC5\u8981\u306A\u6700\u5C11\u8FFD\
      \u52A0\u9802\u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MonochromeLeafTreeRegions.hpp
    title: "\u5168\u8449\u306E\u30E9\u30D9\u30EB\u304C\u4E00\u81F4\u3059\u308B\u6728\
      \u306E\u9023\u7D50\u8A98\u5C0E\u90E8\u5206\u6728\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RootShortcutEccentricityProfile.hpp
    title: "\u8FFD\u52A0\u8FBA\u9577\u3054\u3068\u306B\u6839\u306E\u96E2\u5FC3\u5EA6\
      \u3092\u6700\u5C0F\u5316\u3059\u308B\u6728\u3078\u306E\u4E00\u8FBA\u8FFD\u52A0"
  - icon: ':warning:'
    path: daily/algorithm/SameGenerationAncestorCohorts.hpp
    title: "\u6307\u5B9A k \u7956\u5148\u3092\u5171\u6709\u3059\u308B\u540C\u6DF1\u3055\
      \u306E\u9802\u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SameLineTerminalDistanceTotals.hpp
    title: "\u540C\u5024\u30E9\u30D9\u30EB\u306E\u6728\u9802\u70B9\u5BFE\u8DDD\u96E2\
      \u548C\u306E\u5168\u30E9\u30D9\u30EB\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/TwiceTraversableTreeRewards.hpp
    title: "\u5404\u8FBA\u9AD8\u3005\u4E8C\u56DE\u306E\u6728\u6B69\u9053\u3067\u521D\
      \u56DE\u9802\u70B9\u5831\u916C\u2212\u8FBA\u8CBB\u7528\u306E\u6700\u5927\u5024"
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_28.cpp
    title: tests/sequence_transport/batch2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_30.cpp
    title: tests/sequence_transport/batch2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_41.cpp
    title: tests/sequence_transport/batch2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_28.cpp
    title: tests/sequence_transport/official2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_30.cpp
    title: tests/sequence_transport/official2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_41.cpp
    title: tests/sequence_transport/official2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportRootIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n#include <bit>\n\
    \nnamespace eez::daily::transport_detail {\n// Rooted order, subtree intervals,\
    \ LCA and upward jumps in a single index.\nstruct RootIndex {\n    Tree tree;Preorder\
    \ po;std::vector<std::vector<int>> up;\n    explicit RootIndex(std::span<const\
    \ int> p):tree(p),po(tree){\n        up.emplace_back(p.begin(),p.end());up[0][tree.root]=tree.root;\n\
    \        for(int j=1;j<static_cast<int>(std::bit_width(unsigned(tree.n)));++j){\n\
    \            const auto& prev=up.back();std::vector<int> a(tree.n);\n        \
    \    for(int i=0;i<tree.n;++i)a[i]=prev[prev[i]];\n            up.push_back(std::move(a));\n\
    \        }\n    }\n    int jump(int u,int k)const{for(int j=0;k;++j,k>>=1)if(k&1)u=up[j][u];return\
    \ u;}\n    int lca(int a,int b)const{if(po.contains(a,b))return a;if(po.contains(b,a))return\
    \ b;\n        for(int i=size(up.size());i-->0;)if(!po.contains(up[i][a],b))a=up[i][a];\n\
    \        return up[0][a];}\n    int distance(int a,int b)const{int p=lca(a,b);return\
    \ (tree.depth[a]-tree.depth[p])+(tree.depth[b]-tree.depth[p]);}\n};\n} // namespace\
    \ eez::daily::transport_detail\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportRootIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html\n\
    #include \"TransportPreorder.hpp\"\n#include <bit>\n\nnamespace eez::daily::transport_detail\
    \ {\n// Rooted order, subtree intervals, LCA and upward jumps in a single index.\n\
    struct RootIndex {\n    Tree tree;Preorder po;std::vector<std::vector<int>> up;\n\
    \    explicit RootIndex(std::span<const int> p):tree(p),po(tree){\n        up.emplace_back(p.begin(),p.end());up[0][tree.root]=tree.root;\n\
    \        for(int j=1;j<static_cast<int>(std::bit_width(unsigned(tree.n)));++j){\n\
    \            const auto& prev=up.back();std::vector<int> a(tree.n);\n        \
    \    for(int i=0;i<tree.n;++i)a[i]=prev[prev[i]];\n            up.push_back(std::move(a));\n\
    \        }\n    }\n    int jump(int u,int k)const{for(int j=0;k;++j,k>>=1)if(k&1)u=up[j][u];return\
    \ u;}\n    int lca(int a,int b)const{if(po.contains(a,b))return a;if(po.contains(b,a))return\
    \ b;\n        for(int i=size(up.size());i-->0;)if(!po.contains(up[i][a],b))a=up[i][a];\n\
    \        return up[0][a];}\n    int distance(int a,int b)const{int p=lca(a,b);return\
    \ (tree.depth[a]-tree.depth[p])+(tree.depth[b]-tree.depth[p]);}\n};\n} // namespace\
    \ eez::daily::transport_detail\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/detail/TransportRootIndex.hpp
  requiredBy:
  - daily/algorithm/FarthestTourAfterStationExclusions.hpp
  - daily/algorithm/TwiceTraversableTreeRewards.hpp
  - daily/algorithm/ConditionalTreeCycleLength.hpp
  - daily/algorithm/SameGenerationAncestorCohorts.hpp
  - daily/algorithm/SameLineTerminalDistanceTotals.hpp
  - daily/algorithm/MonochromeLeafTreeRegions.hpp
  - daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp
  - daily/algorithm/RootShortcutEccentricityProfile.hpp
  - tests/sequence_transport/official2_35.cpp
  - tests/sequence_transport/official2_41.cpp
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/batch2_41.cpp
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/batch2_28.cpp
  - tests/sequence_transport/official2_28.cpp
  - tests/sequence_transport/batch2_35.cpp
  - tests/sequence_transport/official2_29.cpp
  - tests/sequence_transport/official2_30.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/detail/TransportRootIndex.hpp
layout: document
redirect_from:
- /library/daily/algorithm/detail/TransportRootIndex.hpp
- /library/daily/algorithm/detail/TransportRootIndex.hpp.html
title: daily/algorithm/detail/TransportRootIndex.hpp
---
