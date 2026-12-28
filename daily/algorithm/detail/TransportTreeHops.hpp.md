---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingTreeTagSurvival.hpp
    title: "\u4EA4\u4E92\u4E00\u6B69\u306E\u6728\u4E0A\u9B3C\u3054\u3063\u3053\u3067\
      \u306E\u751F\u5B58\u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/ExactStepTreeStopWitness.hpp
    title: "\u660E\u793A\u3057\u305F\u6728\u306E\u4E57\u8ECA\u99C5\u304B\u3089\u6307\
      \u5B9A\u6B69\u6570\u306B\u3042\u308B\u505C\u8ECA\u99C5"
  - icon: ':warning:'
    path: daily/algorithm/FarNeighborConnectivityProfile.hpp
    title: "\u9060\u65B9\u306B\u3060\u3051\u9023\u7D61\u7DDA\u3092\u5F35\u3063\u305F\
      \u7DB2\u306E\u6210\u5206\u6570\u5217"
  - icon: ':warning:'
    path: daily/algorithm/MaximumLeafRemovalMileage.hpp
    title: "\u8449\u306E\u4E8C\u70B9\u9593\u3092\u8D70\u3063\u3066\u7247\u65B9\u3092\
      \u64A4\u53BB\u3059\u308B\u6700\u5927\u7DCF\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/algorithm/ThreeTerminalLongestRoadUnion.hpp
    title: "\u4E09\u99C5\u9593\u3092\u7D50\u3076\u6728\u306E\u5171\u7528\u9053\u8DEF\
      \u3092\u6700\u9577\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoPassTreePaintingTour.hpp
    title: "\u4E8C\u99D2\u3067\u4E0B\u5857\u308A\u3068\u4E0A\u5857\u308A\u3092\u884C\
      \u3046\u6728\u5DE1\u56DE\u306E\u6700\u5C11\u624B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/UniformLayerBranchingDepotCenter.hpp
    title: "\u5168\u8449\u306E\u6DF1\u3055\u3068\u6700\u5C0F\u5206\u5C90\u6570\u3092\
      \u6E80\u305F\u3059\u4E2D\u5FC3\u99C5"
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_16.cpp
    title: tests/sequence_transport/batch2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_22.cpp
    title: tests/sequence_transport/batch2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_24.cpp
    title: tests/sequence_transport/batch2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_36.cpp
    title: tests/sequence_transport/batch2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_37.cpp
    title: tests/sequence_transport/batch2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_16.cpp
    title: tests/sequence_transport/official2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_22.cpp
    title: tests/sequence_transport/official2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_24.cpp
    title: tests/sequence_transport/official2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_36.cpp
    title: tests/sequence_transport/official2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_37.cpp
    title: tests/sequence_transport/official2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportTreeHops.hpp
  bundledCode: "#line 2 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportTreeHops.hpp\"\
    \n\nnamespace eez::daily::transport_detail {\nstruct TreeHops {std::vector<int>\
    \ distance,order;};\ninline TreeHops tree_hops(const Tree& t,const std::vector<int>&\
    \ parent,int start) {\n    check(start>=0 && start<t.n);\n    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportTreeHops.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
    #include \"TransportTree.hpp\"\n\nnamespace eez::daily::transport_detail {\nstruct\
    \ TreeHops {std::vector<int> distance,order;};\ninline TreeHops tree_hops(const\
    \ Tree& t,const std::vector<int>& parent,int start) {\n    check(start>=0 && start<t.n);\n\
    \    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/detail/TransportTreeHops.hpp
  requiredBy:
  - daily/algorithm/TwoPassTreePaintingTour.hpp
  - daily/algorithm/AlternatingTreeTagSurvival.hpp
  - daily/algorithm/FarNeighborConnectivityProfile.hpp
  - daily/algorithm/UniformLayerBranchingDepotCenter.hpp
  - daily/algorithm/MaximumLeafRemovalMileage.hpp
  - daily/algorithm/ExactStepTreeStopWitness.hpp
  - daily/algorithm/ThreeTerminalLongestRoadUnion.hpp
  - tests/sequence_transport/batch2_24.cpp
  - tests/sequence_transport/batch2_37.cpp
  - tests/sequence_transport/official2_22.cpp
  - tests/sequence_transport/official2_24.cpp
  - tests/sequence_transport/official2_36.cpp
  - tests/sequence_transport/official2_37.cpp
  - tests/sequence_transport/batch2_16.cpp
  - tests/sequence_transport/official2_16.cpp
  - tests/sequence_transport/batch2_22.cpp
  - tests/sequence_transport/batch2_36.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/detail/TransportTreeHops.hpp
layout: document
redirect_from:
- /library/daily/algorithm/detail/TransportTreeHops.hpp
- /library/daily/algorithm/detail/TransportTreeHops.hpp.html
title: daily/algorithm/detail/TransportTreeHops.hpp
---
