---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedCollectiveInspectionWalks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedCollectiveInspectionWalks.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoundedCollectiveInspectionWalks.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedCollectiveInspectionWalks.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BoundedCollectiveInspectionWalks.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct BoundedCollectiveInspectionWalks\
    \ {\n    using Road=std::pair<int,int>;\n    static std::vector<std::vector<int>>\
    \ build(int n,std::span<const Road> roads,int k){\n        using transport_detail::check;check(1<=k&&k<=n);std::vector<std::vector<int>>g(n);for(auto[u,v]:roads){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \        std::vector<bool> seen(n);std::vector<std::size_t> next(n);std::vector<int>\
    \ stack{0},walk{0};seen[0]=true;int visits=1;\n        while(!stack.empty()){int\
    \ u=stack.back();auto& i=next[u];if(i==g[u].size()){stack.pop_back();if(!stack.empty())walk.push_back(stack.back());continue;}\n\
    \            int v=g[u][i++];if(!seen[v]){seen[v]=true;++visits;walk.push_back(v);stack.push_back(v);}}\n\
    \        check(visits==n);std::size_t limit=(2*std::size_t(n)+k-1)/k;std::vector<std::vector<int>>\
    \ out;\n        for(std::size_t l=0;l<walk.size();l+=limit)out.emplace_back(walk.begin()+l,walk.begin()+std::min(walk.size(),l+limit));\n\
    \        while(int(out.size())<k)out.push_back({0});\n        return out;\n  \
    \  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedCollectiveInspectionWalks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedCollectiveInspectionWalks.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct BoundedCollectiveInspectionWalks {\n    using Road=std::pair<int,int>;\n\
    \    static std::vector<std::vector<int>> build(int n,std::span<const Road> roads,int\
    \ k){\n        using transport_detail::check;check(1<=k&&k<=n);std::vector<std::vector<int>>g(n);for(auto[u,v]:roads){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \        std::vector<bool> seen(n);std::vector<std::size_t> next(n);std::vector<int>\
    \ stack{0},walk{0};seen[0]=true;int visits=1;\n        while(!stack.empty()){int\
    \ u=stack.back();auto& i=next[u];if(i==g[u].size()){stack.pop_back();if(!stack.empty())walk.push_back(stack.back());continue;}\n\
    \            int v=g[u][i++];if(!seen[v]){seen[v]=true;++visits;walk.push_back(v);stack.push_back(v);}}\n\
    \        check(visits==n);std::size_t limit=(2*std::size_t(n)+k-1)/k;std::vector<std::vector<int>>\
    \ out;\n        for(std::size_t l=0;l<walk.size();l+=limit)out.emplace_back(walk.begin()+l,walk.begin()+std::min(walk.size(),l+limit));\n\
    \        while(int(out.size())<k)out.push_back({0});\n        return out;\n  \
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BoundedCollectiveInspectionWalks.hpp
  requiredBy:
  - tests/sequence_transport/official2_35.cpp
  - tests/sequence_transport/batch2_35.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedCollectiveInspectionWalks.hpp
layout: document
title: "\u8907\u6570\u306E\u77ED\u3044\u70B9\u691C\u6B69\u884C\u3067\u5168\u99C5\u3092\
  \u5C11\u306A\u304F\u3068\u3082\u4E00\u5EA6\u8A2A\u308C\u308B"
---

## 問題

連結無向路線網と点検員数 $K$ が与えられる。全駅を訪問する $K$ 本の歩行を構成し、各本の記録駅数を $\lceil2N/K\rceil$ 以下にする。

## API

`build(n, roads, k)`。$1\le K\le N$。各駅列は空でなく、開始点と終点は自由で、各駅の重複訪問も可。網が非連結なら入力エラー。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

全域木を DFS 往復した駅列は $2N-1$ 個で、隣接項は実際の一本の道路で結ばれる。この列を上限 $\lceil2N/K\rceil$ 個ずつの連続片に切ると $K$ 片以下で全駅を覆える。余った担当には任意の駅一つを割り当てればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BoundedCollectiveInspectionWalks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=BoundedCollectiveInspectionWalks;std::vector<P::Road>e{{0,1},{1,2}};
    auto a=P::build(3,e,2);assert(a.size()==2 && a[0].size()<=3 && a[1].size()<=3);
}
~~~
{% endraw %}
