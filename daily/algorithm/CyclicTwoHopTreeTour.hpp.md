---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_41.cpp
    title: tests/sequence_transport/batch2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_41.cpp
    title: tests/sequence_transport/official2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicTwoHopTreeTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicTwoHopTreeTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicTwoHopTreeTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicTwoHopTreeTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CyclicTwoHopTreeTour.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct CyclicTwoHopTreeTour {\n\
    \    static std::optional<std::vector<int>> tour(const std::vector<int>& p){\n\
    \        transport_detail::Tree t(p);if(t.n<=2)return t.order;\n        std::vector<std::vector<int>>\
    \ g(t.n);for(int v:t.order)if(p[v]>=0){g[v].push_back(p[v]);g[p[v]].push_back(v);}\n\
    \        int end=-1;for(int v:t.order)if(g[v].size()>1){int deg=0;for(int u:g[v])deg+=g[u].size()>1;\n\
    \            if(deg>2)return std::nullopt;\n            if(deg<2)end=v;}\n   \
    \     std::vector<int>a,b;for(int prev=-1,v=end,i=0;v!=-1;++i){auto& x=(i%2?b:a);auto&\
    \ y=(i%2?a:b);\n            x.push_back(v);int next=-1;for(int u:g[v]){if(g[u].size()==1)y.push_back(u);else\
    \ if(u!=prev)next=u;}prev=v;v=next;}\n        a.insert(a.end(),b.rbegin(),b.rend());return\
    \ a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicTwoHopTreeTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicTwoHopTreeTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct CyclicTwoHopTreeTour {\n    static std::optional<std::vector<int>>\
    \ tour(const std::vector<int>& p){\n        transport_detail::Tree t(p);if(t.n<=2)return\
    \ t.order;\n        std::vector<std::vector<int>> g(t.n);for(int v:t.order)if(p[v]>=0){g[v].push_back(p[v]);g[p[v]].push_back(v);}\n\
    \        int end=-1;for(int v:t.order)if(g[v].size()>1){int deg=0;for(int u:g[v])deg+=g[u].size()>1;\n\
    \            if(deg>2)return std::nullopt;\n            if(deg<2)end=v;}\n   \
    \     std::vector<int>a,b;for(int prev=-1,v=end,i=0;v!=-1;++i){auto& x=(i%2?b:a);auto&\
    \ y=(i%2?a:b);\n            x.push_back(v);int next=-1;for(int u:g[v]){if(g[u].size()==1)y.push_back(u);else\
    \ if(u!=prev)next=u;}prev=v;v=next;}\n        a.insert(a.end(),b.rbegin(),b.rend());return\
    \ a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CyclicTwoHopTreeTour.hpp
  requiredBy:
  - tests/sequence_transport/official2_41.cpp
  - tests/sequence_transport/batch2_41.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicTwoHopTreeTour.hpp
layout: document
title: "\u6728\u306E\u99C5\u3092\u4E8C\u6B69\u4EE5\u5185\u306E\u30B8\u30E3\u30F3\u30D7\
  \u3067\u4E00\u5DE1\u3059\u308B"
---

## 問題

木の全駅を一回ずつ訪れて戻る。隣り合う訪問駅間が木の距離2以内である巡回順を求める。

## API

`tour(parent)`。閉路の最初は末尾に繰り返さない。1、2 駅も扱う。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

葉を一度除いた芯に三分岐があると、分岐点を巡回順から抜いた一本の道は、三側の奥にそれぞれ端点を必要とし不可能。芯が道なら芯の頂点を交互に往路・復路へ置き、その葉を反対側の列へ並べると隣接する訪問地点の距離は2以下になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicTwoHopTreeTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=CyclicTwoHopTreeTour::tour({-1,0,1,2,2});
    assert(r && r->size()==5);
}
~~~
{% endraw %}
