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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DailyLeafDistanceReattachments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyLeafDistanceReattachments.hpp
  bundledCode: "#line 2 \"daily/algorithm/DailyLeafDistanceReattachments.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/DailyLeafDistanceReattachments.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DailyLeafDistanceReattachments.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct DailyLeafDistanceReattachments\
    \ {\n    struct Day {int leaf,before,after;};struct Plan {std::vector<std::pair<int,int>>\
    \ edges;std::vector<Day> days;};\n    static Plan build(int n,const std::vector<int>&\
    \ distances) {\n        using namespace transport_detail;check(n>=3);Plan p;for(int\
    \ i=1;i<n;++i)p.edges.emplace_back(i-1,i);\n        int attached=n-2;for(int d:distances){check(d>=2&&d<n);if(attached==d-1)p.days.push_back({-1,-1,-1});\n\
    \            else {p.days.push_back({n-1,attached,d-1});attached=d-1;}}\n    \
    \    return p;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyLeafDistanceReattachments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DailyLeafDistanceReattachments.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct DailyLeafDistanceReattachments {\n    struct Day {int leaf,before,after;};struct\
    \ Plan {std::vector<std::pair<int,int>> edges;std::vector<Day> days;};\n    static\
    \ Plan build(int n,const std::vector<int>& distances) {\n        using namespace\
    \ transport_detail;check(n>=3);Plan p;for(int i=1;i<n;++i)p.edges.emplace_back(i-1,i);\n\
    \        int attached=n-2;for(int d:distances){check(d>=2&&d<n);if(attached==d-1)p.days.push_back({-1,-1,-1});\n\
    \            else {p.days.push_back({n-1,attached,d-1});attached=d-1;}}\n    \
    \    return p;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DailyLeafDistanceReattachments.hpp
  requiredBy:
  - tests/sequence_transport/official2_36.cpp
  - tests/sequence_transport/batch2_36.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DailyLeafDistanceReattachments.hpp
layout: document
title: "\u8FBA\u4E00\u7AEF\u306E\u4ED8\u3051\u66FF\u3048\u5217\u3067\u6307\u5B9A\u8449\
  \u9593\u8DDD\u96E2\u3092\u5B9F\u73FE\u3059\u308B\u6728\u306E\u69CB\u6210"
---

## 問題

頂点数と日ごとの距離が与えられる。各日に一本以下の辺の片端を付け替え、指定距離の葉対を持つ初期木と操作列を構成する。

## API

`DailyLeafDistanceReattachments::build(n,distance)` が `Plan{edges,days}` を返す。$N\ge3$、各距離は $2\ldots N-1$。頂点は 0 始まり。各 `Day{leaf,before,after}` は `leaf` の辺を変更する。変更不要の日は 3 要素とも `-1`。

## 計算量

日数を $Q$ として時間・空間ともに $O(N+Q)$。

## なぜ正しいか

初期木は $0,1,\ldots,N-1$ の道とし、最後の頂点だけを可動葉にする。距離 $d$ の日にはその親を $d-1$ に付け替えれば、0 は葉のまま、可動葉からの距離は $d$ となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DailyLeafDistanceReattachments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> ds{4,2,2};
    auto p=DailyLeafDistanceReattachments::build(5,ds);
    assert(p.days[0].leaf==-1 && p.days[1].after==1 && p.days[2].leaf==-1);
}
~~~
{% endraw %}
