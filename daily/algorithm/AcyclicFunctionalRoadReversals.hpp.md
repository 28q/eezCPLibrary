---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_28.cpp
    title: tests/sequence_transport/batch2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_28.cpp
    title: tests/sequence_transport/official2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AcyclicFunctionalRoadReversals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AcyclicFunctionalRoadReversals.hpp
  bundledCode: "#line 2 \"daily/algorithm/AcyclicFunctionalRoadReversals.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AcyclicFunctionalRoadReversals.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AcyclicFunctionalRoadReversals.hpp\"\
    \n\nnamespace eez::daily {\nstruct AcyclicFunctionalRoadReversals {\n    static\
    \ std::uint32_t count(std::span<const int> dest,std::uint32_t mod){\n        using\
    \ namespace transport_detail;check(mod>0);int n=size(dest.size());std::vector<int>\
    \ deg(n),q;bool self=false;\n        for(int i=0;i<n;++i){int v=dest[i];check(0<=v&&v<n);self|=v==i;++deg[v];}\n\
    \        if(self)return 0;\n        for(int i=0;i<n;++i)if(!deg[i])q.push_back(i);\n\
    \        U ans=1%mod;for(std::size_t i=0;i<q.size();++i){ans=2*ans%mod;if(!--deg[dest[q[i]]])q.push_back(dest[q[i]]);}\n\
    \        for(int i=0;i<n;++i)if(deg[i]){U x=1%mod;int v=i;do{deg[v]=0;x=2*x%mod;v=dest[v];}while(v!=i);\n\
    \            ans=ans*((x+2ULL*mod-2)%mod)%mod;}\n        return static_cast<std::uint32_t>(ans);\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AcyclicFunctionalRoadReversals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AcyclicFunctionalRoadReversals.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct AcyclicFunctionalRoadReversals\
    \ {\n    static std::uint32_t count(std::span<const int> dest,std::uint32_t mod){\n\
    \        using namespace transport_detail;check(mod>0);int n=size(dest.size());std::vector<int>\
    \ deg(n),q;bool self=false;\n        for(int i=0;i<n;++i){int v=dest[i];check(0<=v&&v<n);self|=v==i;++deg[v];}\n\
    \        if(self)return 0;\n        for(int i=0;i<n;++i)if(!deg[i])q.push_back(i);\n\
    \        U ans=1%mod;for(std::size_t i=0;i<q.size();++i){ans=2*ans%mod;if(!--deg[dest[q[i]]])q.push_back(dest[q[i]]);}\n\
    \        for(int i=0;i<n;++i)if(deg[i]){U x=1%mod;int v=i;do{deg[v]=0;x=2*x%mod;v=dest[v];}while(v!=i);\n\
    \            ans=ans*((x+2ULL*mod-2)%mod)%mod;}\n        return static_cast<std::uint32_t>(ans);\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AcyclicFunctionalRoadReversals.hpp
  requiredBy:
  - tests/sequence_transport/batch2_28.cpp
  - tests/sequence_transport/official2_28.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AcyclicFunctionalRoadReversals.hpp
layout: document
title: "\u5404\u99C5\u306B\u5F8C\u7D99\u9053\u8DEF\u304C\u4E00\u672C\u3042\u308B\u7DB2\
  \u306E\u7121\u9589\u8DEF\u53CD\u8EE2\u6570"
---

## 問題

各駅から別の駅へ一本の有向道路が出ている。入力道路を任意に反転し、結果に有向閉路がなくなる反転集合の個数を求める。

## API

`AcyclicFunctionalRoadReversals::count(next, mod)`。各駅から `next[v]` へ一本、二駅間の往復は別道路。自己辺があれば無閉路化できないため 0。`mod` は正の 32 bit 整数。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

各弱連結成分は一本の閉路に木が付く。木辺の向きはどちらでも安全。長さ $c$ の閉路上で禁止されるのは両方向に一周できる二通りのみなので、その部分は $2^c-2$ 通り。長さ二の多重辺にも同じ式が当てはまる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AcyclicFunctionalRoadReversals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(AcyclicFunctionalRoadReversals::count(std::vector<int>{1,0,1},100)==4);
}
~~~
{% endraw %}
