---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_20.cpp
    title: tests/sequence_transport/batch2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_20.cpp
    title: tests/sequence_transport/official2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ImplicitHeapTreeDistanceShell.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImplicitHeapTreeDistanceShell.hpp
  bundledCode: "#line 2 \"daily/algorithm/ImplicitHeapTreeDistanceShell.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ImplicitHeapTreeDistanceShell.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/ImplicitHeapTreeDistanceShell.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t implicit_heap_tree_distance_shell(std::uint64_t\
    \ n,std::uint64_t x,std::uint64_t k){\n    using namespace transport_detail;check(x>0\
    \ && x<=n);U ans=0,child=0;\n    auto desc=[&](U v,U d)->U{if(d>=64 || v>(n>>d))return\
    \ 0;\n        return std::min<U>(U{1}<<d,n-(v<<d)+1);\n    };\n    for(U up=0,v=x;v!=0\
    \ && up<=k;++up,child=v,v>>=1){U d=k-up;\n        ans+=desc(v,d)-(child && d?desc(child,d-1):0);\n\
    \    }return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImplicitHeapTreeDistanceShell.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ImplicitHeapTreeDistanceShell.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <algorithm>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t implicit_heap_tree_distance_shell(std::uint64_t n,std::uint64_t\
    \ x,std::uint64_t k){\n    using namespace transport_detail;check(x>0 && x<=n);U\
    \ ans=0,child=0;\n    auto desc=[&](U v,U d)->U{if(d>=64 || v>(n>>d))return 0;\n\
    \        return std::min<U>(U{1}<<d,n-(v<<d)+1);\n    };\n    for(U up=0,v=x;v!=0\
    \ && up<=k;++up,child=v,v>>=1){U d=k-up;\n        ans+=desc(v,d)-(child && d?desc(child,d-1):0);\n\
    \    }return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ImplicitHeapTreeDistanceShell.hpp
  requiredBy:
  - tests/sequence_transport/batch2_20.cpp
  - tests/sequence_transport/official2_20.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ImplicitHeapTreeDistanceShell.hpp
layout: document
title: "\u5DE8\u5927\u306A\u756A\u53F7\u4ED8\u304D\u4E8C\u5206\u6728\u306E\u6307\u5B9A\
  \u8DDD\u96E2\u306B\u3042\u308B\u99C5\u6570"
---

## 問題

頂点番号 1 から N までで親が番号の半分の切り捨てである木を考える。X からちょうど K 辺離れた頂点数を、木を展開せず求める。

## API

`implicit_heap_tree_distance_shell(n,x,k)`。引数と結果は `uint64_t`。$1\le x\le n$、$k\ge0$。$n=2^{64}-1$ にも対応する。

## 計算量

時間 $O(\log N)$、追加空間 $O(1)$。

## なぜ正しいか

目的頂点との最近共通祖先を $x$ から順に遡る。各祖先で必要な深さにある子孫は連続する番号の区間であり、直前に来た子の部分木を除けば重ならない。積を作る前の右シフトで範囲外を判定する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ImplicitHeapTreeDistanceShell.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(implicit_heap_tree_distance_shell(10,2,2)==4);
}
~~~
{% endraw %}
