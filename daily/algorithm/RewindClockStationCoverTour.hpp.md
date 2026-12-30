---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_28.cpp
    title: tests/sequence_transport/batch2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_28.cpp
    title: tests/sequence_transport/official2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RewindClockStationCoverTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewindClockStationCoverTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/RewindClockStationCoverTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RewindClockStationCoverTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RewindClockStationCoverTour.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct RewindClockStationCoverTour\
    \ {\n    struct Result{int maximum;std::vector<std::pair<int,int>> visits;};\n\
    \    static Result solve(std::span<const int> p){\n        using namespace transport_detail;Tree\
    \ t(p);int d=0;for(int u:t.order)d=std::max(d,size(t.child[u].size())+(p[u]>=0));\n\
    \        Result r{d,{}};struct Action{int v,time;bool expand;};std::vector<Action>\
    \ st{{t.root,0,true}};\n        while(!st.empty()){auto[u,time,expand]=st.back();st.pop_back();r.visits.emplace_back(u,time);if(!expand)continue;\n\
    \            const auto &c=t.child[u];int k=size(c.size()),pre=std::min(k,d-time);std::vector<Action>\
    \ next;\n            auto visit=[&](int v){++time;next.push_back({v,time,true});next.push_back({u,time,false});};\n\
    \            int entry=time;for(int j=0;j<pre;++j)visit(c[j]);if(u!=t.root){\n\
    \                time=entry-1-(k-pre);next.push_back({u,time,false});}\n     \
    \       for(int j=pre;j<k;++j)visit(c[j]);\n            st.insert(st.end(),next.rbegin(),next.rend());\n\
    \        }\n        return r;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewindClockStationCoverTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RewindClockStationCoverTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct RewindClockStationCoverTour {\n    struct Result{int maximum;std::vector<std::pair<int,int>>\
    \ visits;};\n    static Result solve(std::span<const int> p){\n        using namespace\
    \ transport_detail;Tree t(p);int d=0;for(int u:t.order)d=std::max(d,size(t.child[u].size())+(p[u]>=0));\n\
    \        Result r{d,{}};struct Action{int v,time;bool expand;};std::vector<Action>\
    \ st{{t.root,0,true}};\n        while(!st.empty()){auto[u,time,expand]=st.back();st.pop_back();r.visits.emplace_back(u,time);if(!expand)continue;\n\
    \            const auto &c=t.child[u];int k=size(c.size()),pre=std::min(k,d-time);std::vector<Action>\
    \ next;\n            auto visit=[&](int v){++time;next.push_back({v,time,true});next.push_back({u,time,false});};\n\
    \            int entry=time;for(int j=0;j<pre;++j)visit(c[j]);if(u!=t.root){\n\
    \                time=entry-1-(k-pre);next.push_back({u,time,false});}\n     \
    \       for(int j=pre;j<k;++j)visit(c[j]);\n            st.insert(st.end(),next.rbegin(),next.rend());\n\
    \        }\n        return r;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RewindClockStationCoverTour.hpp
  requiredBy:
  - tests/sequence_transport/batch2_28.cpp
  - tests/sequence_transport/official2_28.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RewindClockStationCoverTour.hpp
layout: document
title: "\u6642\u523B\u5DFB\u304D\u623B\u3057\u64CD\u4F5C\u3092\u8A31\u3059\u5168\u9802\
  \u70B9\u8A2A\u554F\u9589\u6B69\u9053\u306E\u6700\u5C0F\u6642\u523B\u4E0A\u9650"
---

## 問題

木の根から時刻 0 で出発する。移動は時計を一つ進め、同じ駅でだけ時計を非負の過去に戻せる。同じ駅と時刻の組を再訪せず、全駅訪問後に根へ戻るときの最小最大時刻と行程を求める。

## API

`RewindClockStationCoverTour::solve(parent)` は `Result{maximum, visits}`。親 -1 の根から開始し、駅・時刻は 0 始まり。`visits` の先頭は `(root,0)`、末尾は根。操作数の最小化ではない。

## 計算量

時間・空間 $O(N)$、訪問記録は $3N-2$ 個。

## なぜ正しいか

どの辺も往復が必要なので各駅には異なる正時刻で次数回以上到着し、最大次数 $D$ が下界。子への一往復を、親の時計をちょうど一つ進める操作として組み立てる。時刻 $t$ で着いた非根では、まず $D$ までに可能なだけ子を訪ね、残りの子を訪ねた結果が $t-1$ になる時刻まで一度だけ戻す。子が高々 $D-1$ 個なので戻し先は非負、前半・後半の時刻も重ならない。そこから親へ進むと所望の時刻になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RewindClockStationCoverTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=RewindClockStationCoverTour::solve(std::vector<int>{-1,0,0});
    assert(r.maximum==2 && r.visits.size()==7 && r.visits.back().first==0);
}
~~~
{% endraw %}
