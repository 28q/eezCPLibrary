---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch02.cpp
    title: tests/sequence_transport/batch02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LoadedDequeDispatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LoadedDequeDispatch.hpp
  bundledCode: "#line 2 \"daily/algorithm/LoadedDequeDispatch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LoadedDequeDispatch.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LoadedDequeDispatch.hpp\"\
    \n#include <optional>\n#include <string>\nnamespace eez::daily {\n// Initially\
    \ all cars are parked. A car exits at either end; equal labels allowed.\ninline\
    \ std::optional<std::string> loaded_deque_dispatch(std::span<const int> p,std::span<const\
    \ int> q) {\n    if(p.size()!=q.size())return std::nullopt;\n    const int n=transport_detail::size(p.size());\n\
    \    // stage k, left removals i: record one last move. Triangular storage.\n\
    \    std::vector<std::string> dir(std::size_t(n)+1);dir[0]=\"*\";\n    for(int\
    \ k=0;k<n;++k){\n        auto& next=dir[k+1];next.assign(std::size_t(k)+2,'?');bool\
    \ any=false;\n        for(int i=0;i<=k;++i)if(dir[k][i]!='?'){\n            if(p[i]==q[k]){next[i+1]='L';any=true;}\n\
    \            if(p[n-1-k+i]==q[k]){next[i]='R';any=true;}\n        }\n        if(!any)return\
    \ std::nullopt;\n    }\n    std::size_t i=dir[n].find_first_not_of('?');std::string\
    \ out(n,'?');\n    for(int k=n;k>0;--k){out[k-1]=dir[k][i];i-=out[k-1]=='L';}\n\
    \    return out;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LoadedDequeDispatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LoadedDequeDispatch.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <string>\n\
    namespace eez::daily {\n// Initially all cars are parked. A car exits at either\
    \ end; equal labels allowed.\ninline std::optional<std::string> loaded_deque_dispatch(std::span<const\
    \ int> p,std::span<const int> q) {\n    if(p.size()!=q.size())return std::nullopt;\n\
    \    const int n=transport_detail::size(p.size());\n    // stage k, left removals\
    \ i: record one last move. Triangular storage.\n    std::vector<std::string> dir(std::size_t(n)+1);dir[0]=\"\
    *\";\n    for(int k=0;k<n;++k){\n        auto& next=dir[k+1];next.assign(std::size_t(k)+2,'?');bool\
    \ any=false;\n        for(int i=0;i<=k;++i)if(dir[k][i]!='?'){\n            if(p[i]==q[k]){next[i+1]='L';any=true;}\n\
    \            if(p[n-1-k+i]==q[k]){next[i]='R';any=true;}\n        }\n        if(!any)return\
    \ std::nullopt;\n    }\n    std::size_t i=dir[n].find_first_not_of('?');std::string\
    \ out(n,'?');\n    for(int k=n;k>0;--k){out[k-1]=dir[k][i];i-=out[k-1]=='L';}\n\
    \    return out;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LoadedDequeDispatch.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LoadedDequeDispatch.hpp
layout: document
title: "\u7A4D\u307F\u8FBC\u307F\u6E08\u307F\u306E\u4E21\u7AEF\u304B\u3089\u6307\u5B9A\
  \u9806\u306B\u53D6\u308A\u51FA\u3059"
---

## 問題

両端からしか取り出せない列 $P$ が与えられる。左右いずれかから1個ずつ取り出して列 $Q$ を作れるか求める。値の重複を許す。

## API

`loaded_deque_dispatch(p,q)` は可否・左右の選択列を返す。

全品が最初から入っており、途中の追加はできない。L/R はその時点での左端/右端。両端の値が同じでも片側を固定せず調べる。長さや内容が一致しなければ nullopt。

## 計算量

$N$ は入力要素数。 時間 $O(N^2)$、領域 $O(N^2)$。

## なぜ正しいか

k 個を取り出した時点で左を i 回使ったとする。残りは P[i,N-k+i) と一意に決まる。次の目標と左右の端を比較して遷移し、成功状態から直前の操作を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LoadedDequeDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,1,3}, q{3,1,1,2};
    auto s=loaded_deque_dispatch(p,q); assert(s && s->size()==4);
}
~~~
{% endraw %}
