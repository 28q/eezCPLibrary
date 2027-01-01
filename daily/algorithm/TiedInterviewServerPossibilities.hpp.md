---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_25.cpp
    title: tests/sequence_transport/batch2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_25.cpp
    title: tests/sequence_transport/official2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TiedInterviewServerPossibilities.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TiedInterviewServerPossibilities.hpp
  bundledCode: "#line 2 \"daily/algorithm/TiedInterviewServerPossibilities.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TiedInterviewServerPossibilities.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TiedInterviewServerPossibilities.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct InterviewServerSet{std::uint64_t start;std::vector<int> servers;};\n\
    inline InterviewServerSet tied_interview_server_possibilities(const std::vector<std::uint32_t>&\
    \ duration,int k){\n    using namespace transport_detail;int n=size(duration.size());check(k>0\
    \ && k<=n);for(auto d:duration)check(d>0);\n    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>\
    \ q;for(int i=0;i<k;++i)q.emplace(duration[i],i);\n    std::vector<std::vector<int>>\
    \ ties;int next=k;U end=0;std::vector<bool> can(k);\n    for(;;){auto t=q.top().first;std::vector<int>\
    \ group;while(!q.empty() && q.top().first==t){group.push_back(q.top().second);q.pop();}\n\
    \        if(group.size()>static_cast<std::size_t>(n-next)){end=t;for(int i:group)can[i]=true;break;}\n\
    \        for(int i:group)q.emplace(t+duration[next++],i);\n        if(group.size()>1)ties.push_back(std::move(group));}\n\
    \    for(auto it=ties.rbegin();it!=ties.rend();++it)if(std::any_of(it->begin(),it->end(),[&](int\
    \ v){return can[v];}))for(int v:*it)can[v]=true;\n    std::vector<int> possible;for(int\
    \ i=0;i<k;++i)if(can[i])possible.push_back(i);return {end,std::move(possible)};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TiedInterviewServerPossibilities.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TiedInterviewServerPossibilities.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct InterviewServerSet{std::uint64_t\
    \ start;std::vector<int> servers;};\ninline InterviewServerSet tied_interview_server_possibilities(const\
    \ std::vector<std::uint32_t>& duration,int k){\n    using namespace transport_detail;int\
    \ n=size(duration.size());check(k>0 && k<=n);for(auto d:duration)check(d>0);\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>\
    \ q;for(int i=0;i<k;++i)q.emplace(duration[i],i);\n    std::vector<std::vector<int>>\
    \ ties;int next=k;U end=0;std::vector<bool> can(k);\n    for(;;){auto t=q.top().first;std::vector<int>\
    \ group;while(!q.empty() && q.top().first==t){group.push_back(q.top().second);q.pop();}\n\
    \        if(group.size()>static_cast<std::size_t>(n-next)){end=t;for(int i:group)can[i]=true;break;}\n\
    \        for(int i:group)q.emplace(t+duration[next++],i);\n        if(group.size()>1)ties.push_back(std::move(group));}\n\
    \    for(auto it=ties.rbegin();it!=ties.rend();++it)if(std::any_of(it->begin(),it->end(),[&](int\
    \ v){return can[v];}))for(int v:*it)can[v]=true;\n    std::vector<int> possible;for(int\
    \ i=0;i<k;++i)if(can[i])possible.push_back(i);return {end,std::move(possible)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TiedInterviewServerPossibilities.hpp
  requiredBy:
  - tests/sequence_transport/batch2_25.cpp
  - tests/sequence_transport/official2_25.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TiedInterviewServerPossibilities.hpp
layout: document
title: "\u540C\u6642\u306B\u7A7A\u304F\u4E26\u5217\u51E6\u7406\u5668\u306E\u4EFB\u610F\
  \u9078\u629E\u3067\u6B21\u30BF\u30B9\u30AF\u3092\u62C5\u5F53\u53EF\u80FD\u306A\u51E6\
  \u7406\u5668\u96C6\u5408"
---

## 問題

当初は窓口ごとに一人を割り当て、その後は先着の人から、空いた窓口のいずれかを選ぶ。全ての所要時間がわかるとき次の人が呼ばれる時刻と担当可能な窓口を求める。

## API

`tied_interview_server_possibilities(duration,k)`。全所要時間は正の 32 bit 整数、$1\le k\le N$。窓口 $i$ は時刻 0 に客 $i$ を担当し、同時空きでは任意の割当を許す。

## 計算量

時間 $O(N\log K)$、空間 $O(N+K)$。

## なぜ正しいか

どの窓口を選んでも、完了時刻の多重集合は次の仕事の長さだけで決まる。同時に空く窓口間で担当者の身元を自由に置換できるので、任意の順に割り当てながら各時刻の交換グループを記録する。最終同時空きの候補を逆順に広げれば、その窓口を担当できた全初期番号を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TiedInterviewServerPossibilities.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto x=tied_interview_server_possibilities({3,1,20,2,6,5},3);
    assert(x.start==8 && (x.servers==std::vector<int>{0,1}));
}
~~~
{% endraw %}
