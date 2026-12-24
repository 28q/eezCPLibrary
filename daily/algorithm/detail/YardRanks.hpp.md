---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/CircularBeltDispatch.hpp
    title: "\u5186\u5F62\u30D9\u30EB\u30C8\u3092\u56DE\u3057\u3066\u6307\u5B9A\u9806\
      \u306B\u53D6\u308A\u51FA\u3059"
  - icon: ':warning:'
    path: daily/algorithm/DoubleStackRailYard.hpp
    title: "2\u672C\u306E\u4E26\u5217\u30B9\u30BF\u30C3\u30AF\u3067\u5217\u8ECA\u3092\
      \u4E26\u3079\u66FF\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParallelFifoYard.hpp
    title: "\u4E26\u5217\u306EFIFO\u5F15\u8FBC\u7DDA\u3067\u51FA\u5EAB\u9806\u3092\
      \u7D44\u3080"
  - icon: ':warning:'
    path: daily/algorithm/StreamingDequeDispatch.hpp
    title: "\u7247\u5074\u304B\u3089\u5165\u5EAB\u3057\u4E21\u5074\u304B\u3089\u51FA\
      \u5EAB\u3059\u308B"
  - icon: ':warning:'
    path: tests/sequence_transport/batch02.cpp
    title: tests/sequence_transport/batch02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/detail/YardRanks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/YardRanks.hpp
  bundledCode: "#line 2 \"daily/algorithm/detail/YardRanks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/YardRanks.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/YardRanks.hpp\"\
    \n#include <map>\n#include <optional>\nnamespace eez::daily::transport_detail\
    \ {\ninline std::optional<std::vector<int>> ranks(std::span<const int> p,std::span<const\
    \ int> q){\n    if(p.size()!=q.size())return std::nullopt;\n    int n=size(q.size());std::map<int,int>\
    \ pos;\n    for(int i=0;i<n;++i) check(pos.emplace(q[i],i).second);\n    std::vector<int>\
    \ a(n);std::vector<char> seen(n);\n    for(int i=0;i<n;++i){auto it=pos.find(p[i]);if(it==pos.end())return\
    \ std::nullopt;\n        a[i]=it->second;check(!seen[a[i]]);seen[a[i]]=1;}\n \
    \   return a;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/YardRanks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/detail/YardRanks.hpp.html\n\
    #include \"TransportTree.hpp\"\n#include <map>\n#include <optional>\nnamespace\
    \ eez::daily::transport_detail {\ninline std::optional<std::vector<int>> ranks(std::span<const\
    \ int> p,std::span<const int> q){\n    if(p.size()!=q.size())return std::nullopt;\n\
    \    int n=size(q.size());std::map<int,int> pos;\n    for(int i=0;i<n;++i) check(pos.emplace(q[i],i).second);\n\
    \    std::vector<int> a(n);std::vector<char> seen(n);\n    for(int i=0;i<n;++i){auto\
    \ it=pos.find(p[i]);if(it==pos.end())return std::nullopt;\n        a[i]=it->second;check(!seen[a[i]]);seen[a[i]]=1;}\n\
    \    return a;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/detail/YardRanks.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  - daily/algorithm/CircularBeltDispatch.hpp
  - daily/algorithm/DoubleStackRailYard.hpp
  - daily/algorithm/ParallelFifoYard.hpp
  - daily/algorithm/StreamingDequeDispatch.hpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/detail/YardRanks.hpp
layout: document
redirect_from:
- /library/daily/algorithm/detail/YardRanks.hpp
- /library/daily/algorithm/detail/YardRanks.hpp.html
title: daily/algorithm/detail/YardRanks.hpp
---
