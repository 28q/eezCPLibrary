---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ImplicitBinaryStationNavigation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImplicitBinaryStationNavigation.hpp
  bundledCode: "#line 2 \"daily/algorithm/ImplicitBinaryStationNavigation.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ImplicitBinaryStationNavigation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ImplicitBinaryStationNavigation.hpp\"\
    \n#include <string>\n#include <string_view>\n\nnamespace eez::daily {\nstruct\
    \ ImplicitBinaryStationNavigation {\n    static std::uint64_t finish(std::uint64_t\
    \ x,std::string_view moves){\n        using namespace transport_detail;check(x>0);std::string\
    \ pending;pending.reserve(moves.size());\n        for(char op:moves){if(op=='U'){if(pending.empty()){check(x!=1);x>>=1;}else\
    \ pending.pop_back();}\n            else{check(op=='L'||op=='R');pending.push_back(op);}}\n\
    \        for(char c:pending){if(x>(std::numeric_limits<U>::max()>>1))throw std::overflow_error(\"\
    final station index\");x=2*x+(c=='R');}return x;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImplicitBinaryStationNavigation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ImplicitBinaryStationNavigation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <string>\n#include <string_view>\n\
    \nnamespace eez::daily {\nstruct ImplicitBinaryStationNavigation {\n    static\
    \ std::uint64_t finish(std::uint64_t x,std::string_view moves){\n        using\
    \ namespace transport_detail;check(x>0);std::string pending;pending.reserve(moves.size());\n\
    \        for(char op:moves){if(op=='U'){if(pending.empty()){check(x!=1);x>>=1;}else\
    \ pending.pop_back();}\n            else{check(op=='L'||op=='R');pending.push_back(op);}}\n\
    \        for(char c:pending){if(x>(std::numeric_limits<U>::max()>>1))throw std::overflow_error(\"\
    final station index\");x=2*x+(c=='R');}return x;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ImplicitBinaryStationNavigation.hpp
  requiredBy:
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/official2_29.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ImplicitBinaryStationNavigation.hpp
layout: document
title: "\u9014\u4E2D\u306E\u99C5\u756A\u53F7\u304C\u5DE8\u5927\u306B\u306A\u308B\u4E8C\
  \u5206\u6728\u79FB\u52D5\u306E\u7D42\u70B9\u6574\u7406"
---

## 問題

駅 x の左右の子を 2x,2x+1 とする無限木上で、親・左・右への指示列を実行した終点を求める。

## API

`ImplicitBinaryStationNavigation::finish(start, moves)`。根は1、`U` は親、`L/R` は子を示す。根から上に出る、または未知の指示の場合は例外。最終駅が64 bitに収まらないときのみ `overflow_error`。

## 計算量

時間・空間 $O(\lvert S\rvert)$。

## なぜ正しいか

未相殺の子への移動に続く親への移動は、直前の子移動の逆である。子方向だけのスタックとして保持し、空のときに限って元の番号を親に移す。最後に残った子方向だけが終点の二進表現の接尾辞になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ImplicitBinaryStationNavigation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(ImplicitBinaryStationNavigation::finish(2,"URL")==6);
    assert(ImplicitBinaryStationNavigation::finish(1,std::string(100,'R')+std::string(100,'U'))==1);
}
~~~
{% endraw %}
