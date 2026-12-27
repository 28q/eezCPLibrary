---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_34.cpp
    title: tests/sequence_transport/batch2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_34.cpp
    title: tests/sequence_transport/official2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StationRetirementDistanceTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationRetirementDistanceTotals.hpp
  bundledCode: "#line 2 \"daily/algorithm/StationRetirementDistanceTotals.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StationRetirementDistanceTotals.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/StationRetirementDistanceTotals.hpp\"\
    \n\nnamespace eez::daily {\nstruct StationRetirementDistanceTotals {\n    using\
    \ U=std::uint64_t;\n    static std::vector<U> totals(const std::vector<std::vector<std::uint32_t>>&cost,std::span<const\
    \ int> retire){\n        using namespace transport_detail;int n=size(cost.size());check(retire.size()==cost.size());auto\
    \ d=cost;\n        for(int i=0;i<n;++i)check(d[i].size()==cost.size()&&d[i][i]==0);\n\
    \        std::vector<int> live;std::vector<bool> seen(n);std::vector<U>a(n);\n\
    \        for(int k=n;k-->0;){int v=retire[k];check(0<=v&&v<n&&!seen[v]);seen[v]=true;live.push_back(v);\n\
    \            for(int i=0;i<n;++i)for(int j=0;j<n;++j){U path=U(d[i][v])+d[v][j];if(path<d[i][j])d[i][j]=std::uint32_t(path);}\n\
    \            for(int i:live)for(int j:live)a[k]=add(a[k],d[i][j]);}\n        return\
    \ a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationRetirementDistanceTotals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StationRetirementDistanceTotals.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct StationRetirementDistanceTotals\
    \ {\n    using U=std::uint64_t;\n    static std::vector<U> totals(const std::vector<std::vector<std::uint32_t>>&cost,std::span<const\
    \ int> retire){\n        using namespace transport_detail;int n=size(cost.size());check(retire.size()==cost.size());auto\
    \ d=cost;\n        for(int i=0;i<n;++i)check(d[i].size()==cost.size()&&d[i][i]==0);\n\
    \        std::vector<int> live;std::vector<bool> seen(n);std::vector<U>a(n);\n\
    \        for(int k=n;k-->0;){int v=retire[k];check(0<=v&&v<n&&!seen[v]);seen[v]=true;live.push_back(v);\n\
    \            for(int i=0;i<n;++i)for(int j=0;j<n;++j){U path=U(d[i][v])+d[v][j];if(path<d[i][j])d[i][j]=std::uint32_t(path);}\n\
    \            for(int i:live)for(int j:live)a[k]=add(a[k],d[i][j]);}\n        return\
    \ a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/StationRetirementDistanceTotals.hpp
  requiredBy:
  - tests/sequence_transport/official2_34.cpp
  - tests/sequence_transport/batch2_34.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StationRetirementDistanceTotals.hpp
layout: document
title: "\u99C5\u3092\u9806\u306B\u9589\u9396\u3057\u305F\u969B\u306E\u5168\u99C5\u5BFE\
  \u6700\u77ED\u8DDD\u96E2\u306E\u7DCF\u548C"
---

## 問題

完全有向路線の費用と全駅の閉鎖順が与えられる。各駅を閉じる直前、残る駅のみを経由した全順序付き駅対の最短距離総和を求める。

## API

`totals(cost, retirement)`。非負 32 ビットの完全有向費用行列は対角 0、閉鎖順は駅番号の順列。`uint64_t` の合計を返し、合計が収まらない場合は `overflow_error`。

## 計算量

時間 $O(N^3)$、空間 $O(N^2)$。

## なぜ正しいか

閉鎖を逆順にして中継可能駅を一つずつ開く。新駅 $v$ を経由しない最短路は前のまま、経由する最短路は $i\to v$ と $v\to j$ の二つに分けられる。未開駅を端点とする成分も更新しておけば、次の開通で必要な距離が既にそろう。集計する端点だけをその時点の開駅に限る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StationRetirementDistanceTotals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> c{{0,5},{4,0}};std::vector<int> o{0,1};
    auto a=StationRetirementDistanceTotals::totals(c,o);assert(a[0]==9 && a[1]==0);
}
~~~
{% endraw %}
