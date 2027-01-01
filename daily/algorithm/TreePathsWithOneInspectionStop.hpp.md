---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_36.cpp
    title: tests/sequence_transport/batch2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_36.cpp
    title: tests/sequence_transport/official2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathsWithOneInspectionStop.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePathsWithOneInspectionStop.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreePathsWithOneInspectionStop.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathsWithOneInspectionStop.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreePathsWithOneInspectionStop.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\nstruct TreePathsWithOneInspectionStop\
    \ {\n    static std::uint64_t count(const std::vector<int>& p,const std::vector<int>&\
    \ mark) {\n        using namespace transport_detail;Tree t(p);check(p.size()==mark.size());bits(mark);std::vector<std::array<U,2>>\
    \ f(t.n);U answer=0;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;f[v][mark[v]]=1;for(int u:t.child[v]){\n            auto [a,b]=f[u];answer+=f[v][0]*b+f[v][1]*a;\n\
    \            if(mark[v])f[v][1]+=a;else{f[v][0]+=a;f[v][1]+=b;}}}\n        return\
    \ answer;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePathsWithOneInspectionStop.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathsWithOneInspectionStop.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n\nnamespace eez::daily\
    \ {\nstruct TreePathsWithOneInspectionStop {\n    static std::uint64_t count(const\
    \ std::vector<int>& p,const std::vector<int>& mark) {\n        using namespace\
    \ transport_detail;Tree t(p);check(p.size()==mark.size());bits(mark);std::vector<std::array<U,2>>\
    \ f(t.n);U answer=0;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;f[v][mark[v]]=1;for(int u:t.child[v]){\n            auto [a,b]=f[u];answer+=f[v][0]*b+f[v][1]*a;\n\
    \            if(mark[v])f[v][1]+=a;else{f[v][0]+=a;f[v][1]+=b;}}}\n        return\
    \ answer;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreePathsWithOneInspectionStop.hpp
  requiredBy:
  - tests/sequence_transport/batch2_36.cpp
  - tests/sequence_transport/official2_36.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreePathsWithOneInspectionStop.hpp
layout: document
title: "\u6307\u5B9A\u9802\u70B9\u3092\u3061\u3087\u3046\u3069\u4E00\u3064\u542B\u3080\
  \u6728\u306E\u9802\u70B9\u5BFE\u6570"
---

## 問題

木と検査駅の印が与えられる。異なる二駅を結ぶ道が、両端を含め検査駅をただ一つ通る駅対の数を求める。

## API

`TreePathsWithOneInspectionStop::count(parent,marked)` は `uint64_t` を返す。根の親を `-1`、印を 0/1 で指定する。`marked[v]` は事前に自由に定義できる。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

各部分木で、根から下の端点までに通る印が 0 個・1 個の端点数を持つ。子を順に追加し、すでに統合した側と新しい子側の印の個数の和が 1 になる組を数える。各道はその最浅頂点でただ一度だけ数えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreePathsWithOneInspectionStop.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,1},mark{0,1,0,0};
    assert(TreePathsWithOneInspectionStop::count(p,mark)==5);
}
~~~
{% endraw %}
