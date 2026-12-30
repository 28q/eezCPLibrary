---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_38.cpp
    title: tests/sequence_transport/batch2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_38.cpp
    title: tests/sequence_transport/official2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledCorridorSightseeing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledCorridorSightseeing.hpp
  bundledCode: "#line 2 \"daily/algorithm/ScheduledCorridorSightseeing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledCorridorSightseeing.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ScheduledCorridorSightseeing.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct ScheduledCorridorSightseeing\
    \ {\n    struct Leg{std::uint32_t first,period,travel;};struct Plan{int stops;std::uint64_t\
    \ arrival;};\n    static std::optional<Plan> best(const std::vector<Leg>& legs,std::uint32_t\
    \ visit,std::uint64_t deadline) {\n        using namespace transport_detail;int\
    \ n=size(legs.size());std::vector<std::optional<U>>dp(1,U{0});\n        for(int\
    \ i=0;i<n;++i){auto [first,f,tr]=legs[i];check(f>0);std::vector<std::optional<U>>next(std::size_t(i)+2);\n\
    \            for(int j=0;j<=i;++j)if(dp[j])for(int take=0;take<2;++take){U v=*dp[j],stop=take?visit:0;if(stop>deadline-v)continue;v+=stop;\n\
    \                U wait=v<first?first-v:(f-(v-first)%f)%f;if(wait>deadline-v)continue;v+=wait;if(tr>deadline-v)continue;v+=tr;\n\
    \                auto& d=next[j+take];if(!d||v<*d)d=v;}\n            dp.swap(next);}\n\
    \        for(int j=n;;--j){if(dp[j])return Plan{j,*dp[j]};if(!j)break;}return\
    \ std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledCorridorSightseeing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledCorridorSightseeing.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct ScheduledCorridorSightseeing {\n    struct Leg{std::uint32_t first,period,travel;};struct\
    \ Plan{int stops;std::uint64_t arrival;};\n    static std::optional<Plan> best(const\
    \ std::vector<Leg>& legs,std::uint32_t visit,std::uint64_t deadline) {\n     \
    \   using namespace transport_detail;int n=size(legs.size());std::vector<std::optional<U>>dp(1,U{0});\n\
    \        for(int i=0;i<n;++i){auto [first,f,tr]=legs[i];check(f>0);std::vector<std::optional<U>>next(std::size_t(i)+2);\n\
    \            for(int j=0;j<=i;++j)if(dp[j])for(int take=0;take<2;++take){U v=*dp[j],stop=take?visit:0;if(stop>deadline-v)continue;v+=stop;\n\
    \                U wait=v<first?first-v:(f-(v-first)%f)%f;if(wait>deadline-v)continue;v+=wait;if(tr>deadline-v)continue;v+=tr;\n\
    \                auto& d=next[j+take];if(!d||v<*d)d=v;}\n            dp.swap(next);}\n\
    \        for(int j=n;;--j){if(dp[j])return Plan{j,*dp[j]};if(!j)break;}return\
    \ std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ScheduledCorridorSightseeing.hpp
  requiredBy:
  - tests/sequence_transport/batch2_38.cpp
  - tests/sequence_transport/official2_38.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScheduledCorridorSightseeing.hpp
layout: document
title: "\u5468\u671F\u8FBA\u306E\u5217\u306B\u304A\u3051\u308B\u56FA\u5B9A\u5F85\u6A5F\
  \u6642\u9593\u4ED8\u304D\u9078\u629E\u306E\u7DE0\u5207\u5185\u6700\u5927\u500B\u6570"
---

## 問題

順番の決まった各区間に初便時刻・周期・所要時間がある。各出発駅で一度だけ定時間の観光を選べる。最終駅への締切を守って観光できる最多の駅数を求める。

## API

`ScheduledCorridorSightseeing::best(legs,visit,deadline)` は `optional<Plan{stops,arrival}>`。`Leg{first,period,travel}` は `uint32_t`、周期は正。時刻 0 発。終点駅での観光は数えない。

## 計算量

区間数を $N$ として時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

今までの観光数ごとに各駅へ最も早く着く時刻を保存する。早着は待てば遅い到着と同じ行動が可能である。観光する・しない両方について乗れる最初の便へ丸め、次の駅で同じ観光数の最早時刻だけを残す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ScheduledCorridorSightseeing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using S=ScheduledCorridorSightseeing;
    std::vector<S::Leg> l{{1,5,2},{4,2,1}};
    auto z=S::best(l,2,7);
    assert(z && z->stops==1 && z->arrival==7);
}
~~~
{% endraw %}
