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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayTravelClassObservations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayTravelClassObservations.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneWayTravelClassObservations.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayTravelClassObservations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OneWayTravelClassObservations.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct OneWayTravelClassObservations\
    \ {\n    static std::optional<std::vector<std::uint64_t>> reconcile(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& home,const std::vector<std::int64_t>& diff)\
    \ {\n        using namespace transport_detail;Tree t(p);check(home.size()==p.size()&&diff.size()==p.size());std::vector<U>\
    \ total(home.begin(),home.end()),good(t.n);\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;U demand=0;for(int u:t.child[v]){total[v]+=total[u];demand+=good[u];}\n\
    \            auto s=static_cast<std::int64_t>(total[v]),h=diff[v];if(h < -s||h>s)return\
    \ std::nullopt;\n            U twice=h<0?total[v]-static_cast<U>(-h):total[v]+static_cast<U>(h);\n\
    \            if(twice%2||twice/2<demand)return std::nullopt;\n            good[v]=twice/2;}\n\
    \        return good;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayTravelClassObservations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayTravelClassObservations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct OneWayTravelClassObservations {\n    static std::optional<std::vector<std::uint64_t>>\
    \ reconcile(const std::vector<int>& p,const std::vector<std::uint32_t>& home,const\
    \ std::vector<std::int64_t>& diff) {\n        using namespace transport_detail;Tree\
    \ t(p);check(home.size()==p.size()&&diff.size()==p.size());std::vector<U> total(home.begin(),home.end()),good(t.n);\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;U demand=0;for(int\
    \ u:t.child[v]){total[v]+=total[u];demand+=good[u];}\n            auto s=static_cast<std::int64_t>(total[v]),h=diff[v];if(h\
    \ < -s||h>s)return std::nullopt;\n            U twice=h<0?total[v]-static_cast<U>(-h):total[v]+static_cast<U>(h);\n\
    \            if(twice%2||twice/2<demand)return std::nullopt;\n            good[v]=twice/2;}\n\
    \        return good;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OneWayTravelClassObservations.hpp
  requiredBy:
  - tests/sequence_transport/batch2_36.cpp
  - tests/sequence_transport/official2_36.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneWayTravelClassObservations.hpp
layout: document
title: "\u6839\u4ED8\u304D\u6728\u306E\u7D4C\u8DEF\u3054\u3068\u306E\u4E8C\u7A2E\u4EBA\
  \u6570\u5DEE\u3068\u7247\u65B9\u5411\u7A2E\u5225\u5909\u66F4\u306E\u6574\u5408\u6027"
---

## 問題

根から各駅へ帰る人数と、各駅を通過する上級・普通の人数差が与えられる。移動中に上級から普通への変更だけを許すとき、すべての観測を同時に実現できるか判定する。

## API

`OneWayTravelClassObservations::reconcile(parent,home,signed_difference)` は `optional<vector<uint64_t>>` を返す。`home` は各駅に住む人数（`uint32_t`）、差は上級人数から普通人数を引いた `int64_t`。根発時の等級は自由。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

駅 $v$ の通過人数 $s$ はその部分木の住民数。差を $h$ とすると上級人数は $(s+h)/2$ に一意で、範囲・偶奇の条件が要る。等級は上がらないため、子を通る上級人数の総和は親の上級人数以下でなければならない。この条件なら、まず各子で必要な上級者をそこに割り当て、残りは終着するか進路上で降級させて実現できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneWayTravelClassObservations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0};
    std::vector<std::uint32_t> home{0,1,1};
    std::vector<std::int64_t> dif{2,-1,-1};
    auto r=OneWayTravelClassObservations::reconcile(p,home,dif);
    assert(r && (*r)[0]==2 && (*r)[1]==0);
}
~~~
{% endraw %}
