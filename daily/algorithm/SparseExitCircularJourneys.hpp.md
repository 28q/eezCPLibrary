---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_32.cpp
    title: tests/sequence_transport/batch2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_32.cpp
    title: tests/sequence_transport/official2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseExitCircularJourneys.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseExitCircularJourneys.hpp
  bundledCode: "#line 2 \"daily/algorithm/SparseExitCircularJourneys.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseExitCircularJourneys.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SparseExitCircularJourneys.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct SparseExitCircularJourneys\
    \ {\n    using Edge=std::pair<int,int>;\n    static std::vector<int> counts(int\
    \ n,std::span<const Edge> exits,int s,int k,int mod=998244353){\n        using\
    \ transport_detail::check;check(n>0&&0<=s&&s<n&&k>=0&&mod>0);std::vector<Edge>e(exits.begin(),exits.end());\n\
    \        for(auto[u,v]:e)check(0<=u&&u<n&&0<=v&&v<n&&u!=v&&(u+1==n?0:u+1)!=v);\n\
    \        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());std::vector<int>a(n),value(e.size());a[s]=1%mod;\n\
    \        int head=0;auto slot=[&](int x){return x>=n-head?x-(n-head):head+x;};\n\
    \        for(int step=0;step<k;++step){for(std::size_t i=0;i<e.size();++i)value[i]=a[slot(e[i].first)];\n\
    \            head=head?head-1:n-1;for(std::size_t i=0;i<e.size();++i){int&v=a[slot(e[i].second)];v=int((std::int64_t(v)+value[i])%mod);}}\n\
    \        std::rotate(a.begin(),a.begin()+head,a.end());return a;\n    }\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseExitCircularJourneys.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SparseExitCircularJourneys.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct SparseExitCircularJourneys {\n    using Edge=std::pair<int,int>;\n\
    \    static std::vector<int> counts(int n,std::span<const Edge> exits,int s,int\
    \ k,int mod=998244353){\n        using transport_detail::check;check(n>0&&0<=s&&s<n&&k>=0&&mod>0);std::vector<Edge>e(exits.begin(),exits.end());\n\
    \        for(auto[u,v]:e)check(0<=u&&u<n&&0<=v&&v<n&&u!=v&&(u+1==n?0:u+1)!=v);\n\
    \        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());std::vector<int>a(n),value(e.size());a[s]=1%mod;\n\
    \        int head=0;auto slot=[&](int x){return x>=n-head?x-(n-head):head+x;};\n\
    \        for(int step=0;step<k;++step){for(std::size_t i=0;i<e.size();++i)value[i]=a[slot(e[i].first)];\n\
    \            head=head?head-1:n-1;for(std::size_t i=0;i<e.size();++i){int&v=a[slot(e[i].second)];v=int((std::int64_t(v)+value[i])%mod);}}\n\
    \        std::rotate(a.begin(),a.begin()+head,a.end());return a;\n    }\n};\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SparseExitCircularJourneys.hpp
  requiredBy:
  - tests/sequence_transport/batch2_32.cpp
  - tests/sequence_transport/official2_32.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseExitCircularJourneys.hpp
layout: document
title: "\u5C11\u6570\u306E\u8FFD\u52A0\u51FA\u53E3\u3092\u6301\u3064\u9806\u65B9\u5411\
  \u74B0\u72B6\u7DDA\u306E\u6307\u5B9A\u624B\u6570\u306E\u65C5\u7A0B\u6570"
---

## 問題

順方向の環状線に追加の片道出口が与えられる。指定駅からちょうど $K$ 回移動したときの旅程数を各終点について求める。

## API

`counts(n, exits, s, k, mod)`。既定は $0\to1\to\cdots\to N-1\to0$。余分な `exits` は同じ辺を重ねて数えないため自己辺・既定辺・重複は禁止。結果を駅番号順で返す。

## 計算量

追加辺数 $M$、手数 $K$ に対し時間 $O(N+M\log M+K(M+1))$、空間 $O(N+M)$。

## なぜ正しいか

既定辺だけの遷移は個数配列を一つ巡回シフトすることに等しい。論理座標の先頭索引を一つずらせば要素のコピーは不要。シフト前に各追加辺の始点の値を保存し、シフト後の終点へ足すことで同一ステップ内の連鎖を防ぐ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SparseExitCircularJourneys.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=SparseExitCircularJourneys;std::vector<P::Edge> e{{0,2}};
    auto r=P::counts(3,e,0,2);assert(r[0]==1 && r[2]==1);
}
~~~
{% endraw %}
