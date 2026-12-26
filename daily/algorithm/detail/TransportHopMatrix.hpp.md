---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/FourCityWorldTour.hpp
    title: "\u4E92\u3044\u306B\u7570\u306A\u308B\u56DB\u90FD\u5E02\u3092\u9806\u306B\
      \u7D50\u3076\u6700\u77ED\u8DDD\u96E2\u306E\u5408\u8A08\u3092\u6700\u5927\u306B\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoCappedRouteRoadRetention.hpp
    title: "\u4E8C\u3064\u306E\u65C5\u7A0B\u306E\u4E0A\u9650\u624B\u6570\u3092\u540C\
      \u6642\u306B\u4FDD\u3063\u3066\u9053\u8DEF\u3092\u6700\u591A\u5EC3\u6B62\u3059\
      \u308B"
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportHopMatrix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportHopMatrix.hpp
  bundledCode: "#line 2 \"daily/algorithm/detail/TransportHopMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportHopMatrix.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportHopMatrix.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\ninline std::vector<std::vector<int>>\
    \ hop_matrix(int n,const std::vector<std::pair<int,int>>&arcs,bool directed,std::size_t\
    \ max_cells){\n    check(n>=0);if(n&&std::size_t(n)>max_cells/std::size_t(n))throw\
    \ std::length_error(\"hop matrix cells\");\n    std::vector<std::vector<int>>g(n),d(n,std::vector<int>(n,-1));for(auto[a,b]:arcs){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);if(!directed)g[b].push_back(a);}\n\
    \    for(int s=0;s<n;++s){auto&r=d[s];std::vector<int>q{s};r[s]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int w:g[q[i]])if(r[w]<0){r[w]=r[q[i]]+1;q.push_back(w);}}\n\
    \    return d;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportHopMatrix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportHopMatrix.hpp.html\n\
    #include \"TransportTree.hpp\"\n#include <utility>\nnamespace eez::daily::transport_detail\
    \ {\ninline std::vector<std::vector<int>> hop_matrix(int n,const std::vector<std::pair<int,int>>&arcs,bool\
    \ directed,std::size_t max_cells){\n    check(n>=0);if(n&&std::size_t(n)>max_cells/std::size_t(n))throw\
    \ std::length_error(\"hop matrix cells\");\n    std::vector<std::vector<int>>g(n),d(n,std::vector<int>(n,-1));for(auto[a,b]:arcs){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);if(!directed)g[b].push_back(a);}\n\
    \    for(int s=0;s<n;++s){auto&r=d[s];std::vector<int>q{s};r[s]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int w:g[q[i]])if(r[w]<0){r[w]=r[q[i]]+1;q.push_back(w);}}\n\
    \    return d;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/detail/TransportHopMatrix.hpp
  requiredBy:
  - daily/algorithm/TwoCappedRouteRoadRetention.hpp
  - daily/algorithm/FourCityWorldTour.hpp
  - tests/sequence_transport/official2_13.cpp
  - tests/sequence_transport/batch2_13.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/detail/TransportHopMatrix.hpp
layout: document
redirect_from:
- /library/daily/algorithm/detail/TransportHopMatrix.hpp
- /library/daily/algorithm/detail/TransportHopMatrix.hpp.html
title: daily/algorithm/detail/TransportHopMatrix.hpp
---
