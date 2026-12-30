---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_05.cpp
    title: tests/sequence_transport/batch2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_05.cpp
    title: tests/sequence_transport/official2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuadraticDayReturnEarnings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadraticDayReturnEarnings.hpp
  bundledCode: "#line 2 \"daily/algorithm/QuadraticDayReturnEarnings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/QuadraticDayReturnEarnings.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/QuadraticDayReturnEarnings.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,std::uint64_t>\
    \ quadratic_day_return(std::span<const std::uint32_t>reward,\n        std::span<const\
    \ std::pair<int,int>>arcs,int s,std::uint32_t c,std::uint64_t day_limit=1000000){\n\
    \    using namespace transport_detail;int n=size(reward.size());check(s>=0&&s<n&&c>0);for(auto\
    \ [u,v]:arcs)check(u>=0&&u<n&&v>=0&&v<n);\n    U days=*std::max_element(reward.begin(),reward.end())/c;if(days>day_limit)throw\
    \ std::length_error(\"quadratic return day cap\");\n    std::vector<std::optional<U>>d(n),next(n);d[s]=0;std::pair<U,U>ans{0,0};for(U\
    \ day=1;day<=days;++day){\n        std::fill(next.begin(),next.end(),std::nullopt);for(auto\
    \ [u,v]:arcs)if(d[u]){U x=*d[u]+reward[v];if(!next[v]||x>*next[v])next[v]=x;}\n\
    \        d.swap(next);U penalty=U(c)*day*day;if(d[s]&&*d[s]>penalty&&*d[s]-penalty>ans.first)ans={*d[s]-penalty,day};}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadraticDayReturnEarnings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/QuadraticDayReturnEarnings.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::pair<std::uint64_t,std::uint64_t> quadratic_day_return(std::span<const\
    \ std::uint32_t>reward,\n        std::span<const std::pair<int,int>>arcs,int s,std::uint32_t\
    \ c,std::uint64_t day_limit=1000000){\n    using namespace transport_detail;int\
    \ n=size(reward.size());check(s>=0&&s<n&&c>0);for(auto [u,v]:arcs)check(u>=0&&u<n&&v>=0&&v<n);\n\
    \    U days=*std::max_element(reward.begin(),reward.end())/c;if(days>day_limit)throw\
    \ std::length_error(\"quadratic return day cap\");\n    std::vector<std::optional<U>>d(n),next(n);d[s]=0;std::pair<U,U>ans{0,0};for(U\
    \ day=1;day<=days;++day){\n        std::fill(next.begin(),next.end(),std::nullopt);for(auto\
    \ [u,v]:arcs)if(d[u]){U x=*d[u]+reward[v];if(!next[v]||x>*next[v])next[v]=x;}\n\
    \        d.swap(next);U penalty=U(c)*day*day;if(d[s]&&*d[s]>penalty&&*d[s]-penalty>ans.first)ans={*d[s]-penalty,day};}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/QuadraticDayReturnEarnings.hpp
  requiredBy:
  - tests/sequence_transport/official2_05.cpp
  - tests/sequence_transport/batch2_05.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuadraticDayReturnEarnings.hpp
layout: document
title: "\u9589\u6B69\u9053\u306E\u9802\u70B9\u5229\u5F97\u548C\u304B\u3089\u6B69\u6570\
  \u4E8C\u4E57\u8CBB\u7528\u3092\u5F15\u3044\u305F\u6700\u5927\u5024"
---

## 問題

有向道路を一日ごとに進み訪問都市で収入を得る。始点に戻る日数Tに対する二乗費用を引いた最大利益と最短の最適日数。

## API

`quadratic_day_return(reward,arcs,start,c,day_limit)`。都市への再訪でも同じ報酬、出発時は報酬なし。初期状態で終了可能。$c>0$。必要日数の理論上限が `day_limit`（既定 1,000,000）を超えれば `length_error`。

## 計算量

$T=\lfloor\max_v R_v/c\rfloor$ として時間 $O((T+1)(N+M))$、空間 $O(N)$。

## なぜ正しいか

$t$ 日後の収益は最大でも $t\max R_v$。$ct^2$ がこれを越えた日以降は 0 日の答えに勝てない。上限まで各都市にちょうど $t$ 日で着く最大の累積収益を更新して始点へ帰った候補だけを比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/QuadraticDayReturnEarnings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> r{3,9};std::vector<std::pair<int,int>>e{{0,1},{1,0}};
    assert(quadratic_day_return(r,e,0,1).first==8);
}
~~~
{% endraw %}
