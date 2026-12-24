---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch01.cpp
    title: tests/sequence_transport/batch01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LineSweepAgents.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineSweepAgents.hpp
  bundledCode: "#line 2 \"daily/algorithm/LineSweepAgents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LineSweepAgents.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LineSweepAgents.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct LineSweepPlan\
    \ {\n    std::int64_t time;\n    struct Trip {int agent;std::int32_t first,last;};\n\
    \    std::vector<Trip> trips; // from the named agent via first to last\n};\n\
    inline std::optional<LineSweepPlan> line_sweep_agents(std::span<const std::int32_t>\
    \ agents,\n        std::span<const std::int32_t> targets) {\n    using namespace\
    \ transport_detail;using I=std::int64_t;\n    if(targets.empty())return LineSweepPlan{0,{}};\n\
    \    if(agents.empty())return std::nullopt;\n    std::vector<std::pair<std::int32_t,int>>\
    \ a;std::vector<std::int32_t> p(targets.begin(),targets.end());\n    for(int i=0,n=size(agents.size());i<n;++i)a.emplace_back(agents[i],i);\n\
    \    std::sort(p.begin(),p.end());std::sort(a.begin(),a.end());\n    auto cover=[&](I\
    \ time,LineSweepPlan* plan){\n        std::size_t j=0;\n        for(auto [xx,id]:a)\
    \ {\n            if(j==p.size())break;\n            const I x=xx,l=p[j],d=std::max<I>(0,x-l);\n\
    \            if(d>time)return false;\n            const bool left=time-2*d >=\
    \ (time-d)/2;\n            const I reach=x+(left?time-2*d:(time-d)/2);\n     \
    \       const auto b=j;while(j<p.size() && p[j]<=reach)++j;\n            if(plan\
    \ && b<j)plan->trips.push_back({id,left?p[b]:p[j-1],left?p[j-1]:p[b]});\n    \
    \    }\n        return j==p.size();\n    };\n    I lo=-1,hi=2*(I(std::max(a.back().first,p.back()))-std::min(a.front().first,p.front()));\n\
    \    while(hi-lo>1){I m=lo+(hi-lo)/2;if(cover(m,nullptr))hi=m;else lo=m;}\n  \
    \  LineSweepPlan ans{hi,{}};cover(hi,&ans);return ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineSweepAgents.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineSweepAgents.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct LineSweepPlan {\n    std::int64_t time;\n   \
    \ struct Trip {int agent;std::int32_t first,last;};\n    std::vector<Trip> trips;\
    \ // from the named agent via first to last\n};\ninline std::optional<LineSweepPlan>\
    \ line_sweep_agents(std::span<const std::int32_t> agents,\n        std::span<const\
    \ std::int32_t> targets) {\n    using namespace transport_detail;using I=std::int64_t;\n\
    \    if(targets.empty())return LineSweepPlan{0,{}};\n    if(agents.empty())return\
    \ std::nullopt;\n    std::vector<std::pair<std::int32_t,int>> a;std::vector<std::int32_t>\
    \ p(targets.begin(),targets.end());\n    for(int i=0,n=size(agents.size());i<n;++i)a.emplace_back(agents[i],i);\n\
    \    std::sort(p.begin(),p.end());std::sort(a.begin(),a.end());\n    auto cover=[&](I\
    \ time,LineSweepPlan* plan){\n        std::size_t j=0;\n        for(auto [xx,id]:a)\
    \ {\n            if(j==p.size())break;\n            const I x=xx,l=p[j],d=std::max<I>(0,x-l);\n\
    \            if(d>time)return false;\n            const bool left=time-2*d >=\
    \ (time-d)/2;\n            const I reach=x+(left?time-2*d:(time-d)/2);\n     \
    \       const auto b=j;while(j<p.size() && p[j]<=reach)++j;\n            if(plan\
    \ && b<j)plan->trips.push_back({id,left?p[b]:p[j-1],left?p[j-1]:p[b]});\n    \
    \    }\n        return j==p.size();\n    };\n    I lo=-1,hi=2*(I(std::max(a.back().first,p.back()))-std::min(a.front().first,p.front()));\n\
    \    while(hi-lo>1){I m=lo+(hi-lo)/2;if(cover(m,nullptr))hi=m;else lo=m;}\n  \
    \  LineSweepPlan ans{hi,{}};cover(hi,&ans);return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LineSweepAgents.hpp
  requiredBy:
  - tests/sequence_transport/batch01.cpp
  timestamp: '2026-12-25 01:47:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LineSweepAgents.hpp
layout: document
title: "\u8907\u6570\u306E\u8D70\u8005\u3067\u6570\u76F4\u7DDA\u4E0A\u306E\u5730\u70B9\
  \u3092\u3059\u3079\u3066\u5DE1\u308B"
---

## 問題

数直線上の走者の初期位置と対象地点が与えられる。全走者が速さ1で同時に動き、誰かが各地点を訪れるまでの最小時間を求める。

## API

`line_sweep_agents(agents,targets)` は最小時間・走者ごとの訪問順を表す2つの端点を返す。

座標は int32_t、重複可。走者0人かつ対象ありは nullopt。各 trip は入力走者の0始まり番号と、現在地から順に訪れる2端点。出発点に戻る必要はない。

## 計算量

$A$ は走者数、$B$ は対象数、$W$ は全座標の幅。 時間 $O(A\log A+B\log B+(A+B)\log(W+2))$、補助領域 $O(A+B)$。

## なぜ正しいか

時間を固定して、走者を左から順に使う。残りの最左地点を含む区間を担当するとき、左端を先に踏む場合と右端を先に踏む場合のうち、遠くまで届く方を採用する。交差した担当は重なる境界で入れ替えられるため、後続の走者に残す接尾辞を最小にする貪欲で十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineSweepAgents.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> runners{0,10}, points{-2,1,9};
    auto s=line_sweep_agents(runners,points);
    assert(s && s->time==4);
}
~~~
{% endraw %}
