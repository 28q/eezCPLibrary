---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_31.cpp
    title: tests/sequence_transport/batch2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_31.cpp
    title: tests/sequence_transport/official2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConcaveFareReassignmentLoss.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConcaveFareReassignmentLoss.hpp
  bundledCode: "#line 2 \"daily/algorithm/ConcaveFareReassignmentLoss.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ConcaveFareReassignmentLoss.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ConcaveFareReassignmentLoss.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\nstruct ConcaveFareReassignmentLoss\
    \ {\n    using I=std::int64_t;struct Group{int from,to;std::uint32_t count;};\n\
    \    static int loss(int n,std::span<const Group> groups,int mod=1000002013){\n\
    \        using namespace transport_detail;check(n>0&&mod>0);(void)size(groups.size());\n\
    \        auto fare=[&](int d){return (I(n)*d-I(d)*(d-1)/2)%mod;};\n        std::vector<std::tuple<int,int,std::uint32_t>>\
    \ events;I ans=0;\n        for(auto[a,b,c]:groups){check(0<=a&&a<b&&b<n);if(c){events.emplace_back(a,0,c);events.emplace_back(b,1,c);ans=(ans+fare(b-a)*(c%std::uint32_t(mod)))%mod;}}\n\
    \        std::sort(events.begin(),events.end());std::vector<std::pair<int,std::uint32_t>>\
    \ open;\n        for(auto[x,close,c]:events){if(!close){open.emplace_back(x,c);continue;}while(c){auto\
    \ &[a,k]=open.back();auto z=std::min(k,c);\n                ans=(ans-fare(x-a)*(z%std::uint32_t(mod)))%mod;c-=z;k-=z;if(k==0)open.pop_back();}}\n\
    \        return int((ans+mod)%mod);\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConcaveFareReassignmentLoss.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConcaveFareReassignmentLoss.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <tuple>\n\nnamespace eez::daily\
    \ {\nstruct ConcaveFareReassignmentLoss {\n    using I=std::int64_t;struct Group{int\
    \ from,to;std::uint32_t count;};\n    static int loss(int n,std::span<const Group>\
    \ groups,int mod=1000002013){\n        using namespace transport_detail;check(n>0&&mod>0);(void)size(groups.size());\n\
    \        auto fare=[&](int d){return (I(n)*d-I(d)*(d-1)/2)%mod;};\n        std::vector<std::tuple<int,int,std::uint32_t>>\
    \ events;I ans=0;\n        for(auto[a,b,c]:groups){check(0<=a&&a<b&&b<n);if(c){events.emplace_back(a,0,c);events.emplace_back(b,1,c);ans=(ans+fare(b-a)*(c%std::uint32_t(mod)))%mod;}}\n\
    \        std::sort(events.begin(),events.end());std::vector<std::pair<int,std::uint32_t>>\
    \ open;\n        for(auto[x,close,c]:events){if(!close){open.emplace_back(x,c);continue;}while(c){auto\
    \ &[a,k]=open.back();auto z=std::min(k,c);\n                ans=(ans-fare(x-a)*(z%std::uint32_t(mod)))%mod;c-=z;k-=z;if(k==0)open.pop_back();}}\n\
    \        return int((ans+mod)%mod);\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ConcaveFareReassignmentLoss.hpp
  requiredBy:
  - tests/sequence_transport/batch2_31.cpp
  - tests/sequence_transport/official2_31.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConcaveFareReassignmentLoss.hpp
layout: document
title: "\u51F9\u8CBB\u7528\u306E\u59CB\u7D42\u70B9\u5BFE\u5FDC\u4ED8\u3051\u306B\u3088\
  \u308B\u7DCF\u8CBB\u7528\u6700\u5C0F\u5316\u306E\u6539\u5584\u91CF"
---

## 問題

前向きの路線と乗客群の乗降駅が与えられる。駅ごとの乗降人数を変えずに乗車駅と降車駅を対応させ直すとき、元の運賃総額と最小総額の差を求める。

## API

`loss(n, groups, mod)`。`Group{乗車駅,降車駅,人数}` は 0 始まりで前向き。$d$ 区間の運賃は $Nd-d(d-1)/2$。駅で乗降が重なる人同士も対応可能。空群は結果に影響しない。

## 計算量

群数 $G$ に対し時間 $O(G\log G)$、空間 $O(G)$。

## なぜ正しいか

$a\le b\le c\le d$ の二群が別々に $a\to c,b\to d$ と対応しているとき、$a\to d,b\to c$ に換えても総運賃は増えない。運賃の距離当たり増分が非増加だからである。したがって各降車について最も新しい乗車から順に割り当ててよい。同駅では乗車を先に積み、元の運賃との差を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ConcaveFareReassignmentLoss.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=ConcaveFareReassignmentLoss;std::vector<P::Group> a{{0,2,1},{2,5,1}};
    assert(P::loss(6,a)==6);
}
~~~
{% endraw %}
