---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_14.cpp
    title: tests/sequence_transport/batch2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_14.cpp
    title: tests/sequence_transport/official2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SpanBoundedConnectedTreeCrews.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpanBoundedConnectedTreeCrews.hpp
  bundledCode: "#line 2 \"daily/algorithm/SpanBoundedConnectedTreeCrews.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/SpanBoundedConnectedTreeCrews.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SpanBoundedConnectedTreeCrews.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::uint32_t span_bounded_connected_tree_crews(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& h,std::uint32_t d,std::uint32_t\
    \ mod){\n    using namespace transport_detail;\n    Tree t(p);check(h.size()==p.size()\
    \ && mod);\n    std::vector<std::vector<int>> a=t.child;\n    for(int v:t.order)if(v!=t.root)a[v].push_back(p[v]);\n\
    \    std::vector<U> ways(t.n);std::vector<std::pair<int,int>> q;U ans=0;\n   \
    \ for(int r=0;r<t.n;++r){\n        q.clear();q.emplace_back(r,-1);ways[r]=1%mod;\n\
    \        for(std::size_t i=0;i<q.size();++i){\n            auto [v,from]=q[i];\n\
    \            for(int u:a[v])if(u!=from && (h[u]>h[r] || (h[u]==h[r] && u>r)) &&\
    \ std::int64_t(h[u])-h[r]<=d){\n                q.emplace_back(u,v);ways[u]=1%mod;\n\
    \            }\n        }\n        for(auto it=q.rbegin();it!=q.rend();++it){auto\
    \ [v,from]=*it;if(from!=-1)ways[from]=ways[from]*(1+ways[v])%mod;}\n        ans=(ans+ways[r])%mod;\n\
    \    }\n    return static_cast<std::uint32_t>(ans);\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpanBoundedConnectedTreeCrews.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SpanBoundedConnectedTreeCrews.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t span_bounded_connected_tree_crews(const std::vector<int>&\
    \ p,const std::vector<std::int32_t>& h,std::uint32_t d,std::uint32_t mod){\n \
    \   using namespace transport_detail;\n    Tree t(p);check(h.size()==p.size()\
    \ && mod);\n    std::vector<std::vector<int>> a=t.child;\n    for(int v:t.order)if(v!=t.root)a[v].push_back(p[v]);\n\
    \    std::vector<U> ways(t.n);std::vector<std::pair<int,int>> q;U ans=0;\n   \
    \ for(int r=0;r<t.n;++r){\n        q.clear();q.emplace_back(r,-1);ways[r]=1%mod;\n\
    \        for(std::size_t i=0;i<q.size();++i){\n            auto [v,from]=q[i];\n\
    \            for(int u:a[v])if(u!=from && (h[u]>h[r] || (h[u]==h[r] && u>r)) &&\
    \ std::int64_t(h[u])-h[r]<=d){\n                q.emplace_back(u,v);ways[u]=1%mod;\n\
    \            }\n        }\n        for(auto it=q.rbegin();it!=q.rend();++it){auto\
    \ [v,from]=*it;if(from!=-1)ways[from]=ways[from]*(1+ways[v])%mod;}\n        ans=(ans+ways[r])%mod;\n\
    \    }\n    return static_cast<std::uint32_t>(ans);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SpanBoundedConnectedTreeCrews.hpp
  requiredBy:
  - tests/sequence_transport/official2_14.cpp
  - tests/sequence_transport/batch2_14.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SpanBoundedConnectedTreeCrews.hpp
layout: document
title: "\u9802\u70B9\u91CD\u307F\u306E\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\
  \u5DEE\u304C D \u4EE5\u4E0B\u306E\u6728\u306E\u9023\u7D50\u90E8\u5206\u96C6\u5408\
  \u6570"
---

## 問題

各頂点に標高のある木に対し、標高の最大値と最小値の差が D 以下となる空でない連結頂点集合の個数を求める。

## API

`span_bounded_connected_tree_crews(parent, height, d, mod)`。標高は `int32_t`、許容差・法は `uint32_t` (`mod>0`)。

## 計算量

時間 $O(N^2)$、補助空間 $O(N)$。

## なぜ正しいか

各集合を (標高, 番号) が最小の一意な頂点に帰属させる。そこから合法な頂点だけを辿ると、子側は選ばないか、子を含む連結集合を一つ選ぶかで独立。積を取って各最小頂点に足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SpanBoundedConnectedTreeCrews.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(span_bounded_connected_tree_crews({-1,0,1},{0,2,0},1,100)==3);
}
~~~
{% endraw %}
