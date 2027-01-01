---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_07.cpp
    title: tests/sequence_transport/batch2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_07.cpp
    title: tests/sequence_transport/official2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClockTreeStarts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClockTreeStarts.hpp
  bundledCode: "#line 2 \"daily/algorithm/ClockTreeStarts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ClockTreeStarts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ClockTreeStarts.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int> clock_tree_starts(std::span<const\
    \ int>reading,std::span<const std::pair<int,int>>roads){\n    using namespace\
    \ transport_detail;int n=size(reading.size());check(n>0&&roads.size()==std::size_t(n-1));for(int\
    \ x:reading)check(x>=1&&x<=12);\n    std::vector<std::vector<int>>g(n);for(auto\
    \ [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);}\n\
    \    if(n==1)return reading[0]==12?std::vector<int>{0}:std::vector<int>{};\n \
    \   std::vector<int>c(n,-1),q{0};c[0]=0;int sum[2]{};\n    for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];sum[c[u]]=(sum[c[u]]+reading[u])%12;for(int v:g[u])if(c[v]<0){c[v]=1-c[u];q.push_back(v);}}\n\
    \    check(q.size()==reading.size());std::vector<int>ans;\n    for(int v=0;v<n;++v)if((sum[c[v]]+12-sum[1-c[v]])%12<=1)ans.push_back(v);\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClockTreeStarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ClockTreeStarts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> clock_tree_starts(std::span<const int>reading,std::span<const\
    \ std::pair<int,int>>roads){\n    using namespace transport_detail;int n=size(reading.size());check(n>0&&roads.size()==std::size_t(n-1));for(int\
    \ x:reading)check(x>=1&&x<=12);\n    std::vector<std::vector<int>>g(n);for(auto\
    \ [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);}\n\
    \    if(n==1)return reading[0]==12?std::vector<int>{0}:std::vector<int>{};\n \
    \   std::vector<int>c(n,-1),q{0};c[0]=0;int sum[2]{};\n    for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];sum[c[u]]=(sum[c[u]]+reading[u])%12;for(int v:g[u])if(c[v]<0){c[v]=1-c[u];q.push_back(v);}}\n\
    \    check(q.size()==reading.size());std::vector<int>ans;\n    for(int v=0;v<n;++v)if((sum[c[v]]+12-sum[1-c[v]])%12<=1)ans.push_back(v);\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ClockTreeStarts.hpp
  requiredBy:
  - tests/sequence_transport/official2_07.cpp
  - tests/sequence_transport/batch2_07.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClockTreeStarts.hpp
layout: document
title: "\u5230\u7740\u6642\u306B\u9802\u70B9\u5024\u3092\u6CD512\u3067\u52A0\u7B97\
  \u3059\u308B\u6728\u6B69\u9053\u306E\u5168\u9802\u70B9\u4E00\u81F4\u306E\u59CB\u70B9"
---

## 問題

木の辺を歩き到着した都市の時計が一つ進む。初期位置は進めない。全時計を同時に12にできる出発点を全列挙。

## API

`clock_tree_starts(reading,roads)`。初期値は 1～12、木は空以外。0 手での成功も可。戻り値は昇順の出発頂点。根を変えて全探索せずに判定する。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

木の二部彩色を考える。閉歩道の到着回数は両色で同数、始点と異なる色で止まると相手色が一回多い。よって両色の時計和の差（始点色−相手色）は 12 を法として 0 または 1 が必要。葉を整理する深さ優先往復で、葉と親の間を必要回数往復して根以外を 12 にし、最後の根も 12 なら終了する。根が 1 のときは最後に根へ戻る直前で終了できる。単頂点では移動できないので初めから 12 のときだけ成功する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ClockTreeStarts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>v{11,12};std::vector<std::pair<int,int>>e{{0,1}};
    assert((clock_tree_starts(v,e)==std::vector<int>{1}));
}
~~~
{% endraw %}
