---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/AffineDescendantJumpToLeaf.hpp
    title: "\u4EFB\u610F\u306E\u5B50\u5B6B\u3078\u6709\u6599\u3067\u4E57\u308A\u7D99\
      \u304E\u8449\u3078\u5230\u9054\u3059\u308B\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/OneStepLiftsToCommonRootRoute.hpp
    title: "\u5404\u99C5\u3092\u4E00\u6BB5\u307E\u3067\u4E0A\u3052\u3066\u4E00\u672C\
      \u306E\u9996\u90FD\u884C\u304D\u8DEF\u7DDA\u306B\u305D\u308D\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PreorderBandNearestLeaf.hpp
    title: "\u6DF1\u3055\u512A\u5148\u756A\u53F7\u306E\u7BC4\u56F2\u3092\u6307\u5B9A\
      \u3057\u305F\u6700\u5BC4\u308A\u7D42\u7AEF\u99C5"
  - icon: ':warning:'
    path: daily/algorithm/ToggleDetourDfsRootCounts.hpp
    title: "\u8FC2\u56DE\u9053\u8DEF\u306E\u958B\u9589\u5F8C\u3082\u5143\u306E\u6728\
      \u3092\u6DF1\u3055\u512A\u5148\u3067\u5F97\u3089\u308C\u308B\u8D77\u70B9\u6570"
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_21.cpp
    title: tests/sequence_transport/batch2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_22.cpp
    title: tests/sequence_transport/batch2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_21.cpp
    title: tests/sequence_transport/official2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_22.cpp
    title: tests/sequence_transport/official2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportPreorder.hpp
  bundledCode: "#line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    };\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportPreorder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
    #include \"TransportTree.hpp\"\n#include <utility>\nnamespace eez::daily::transport_detail\
    \ {\nstruct Preorder{\n    std::vector<int> first,past,at;\n    explicit Preorder(const\
    \ Tree& t):first(t.n),past(t.n){\n        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/detail/TransportPreorder.hpp
  requiredBy:
  - daily/algorithm/PreorderBandNearestLeaf.hpp
  - daily/algorithm/AffineDescendantJumpToLeaf.hpp
  - daily/algorithm/OneStepLiftsToCommonRootRoute.hpp
  - daily/algorithm/ToggleDetourDfsRootCounts.hpp
  - tests/sequence_transport/official2_22.cpp
  - tests/sequence_transport/batch2_21.cpp
  - tests/sequence_transport/batch2_22.cpp
  - tests/sequence_transport/official2_21.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/detail/TransportPreorder.hpp
layout: document
redirect_from:
- /library/daily/algorithm/detail/TransportPreorder.hpp
- /library/daily/algorithm/detail/TransportPreorder.hpp.html
title: daily/algorithm/detail/TransportPreorder.hpp
---
