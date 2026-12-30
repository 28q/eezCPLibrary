---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_26.cpp
    title: tests/sequence_transport/batch2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_26.cpp
    title: tests/sequence_transport/official2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingTimeAndFareItinerary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingTimeAndFareItinerary.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncreasingTimeAndFareItinerary.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingTimeAndFareItinerary.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IncreasingTimeAndFareItinerary.hpp\"\
    \n#include <map>\n#include <iterator>\n\nnamespace eez::daily {\nstruct IncreasingTimeAndFareItinerary\
    \ {\n    struct Road{int from,to;std::int64_t weight;};\n    static std::vector<int>\
    \ solve(int n,std::span<const Road> e) {\n        using namespace transport_detail;check(n>=0);int\
    \ m=size(e.size()),best=-1;\n        std::vector<std::map<std::int64_t,int>> frontier(n);std::vector<int>\
    \ len(m,1),prev(m,-1);\n        for(int i=0;i<m;++i){\n            auto [u,v,w]=e[i];check(0<=u&&u<n&&0<=v&&v<n);\n\
    \            auto p=frontier[u].lower_bound(w);\n            if(p!=frontier[u].begin()){prev[i]=std::prev(p)->second;len[i]=len[prev[i]]+1;}\n\
    \            if(best<0||len[best]<len[i])best=i;\n            auto &f=frontier[v];auto\
    \ j=f.lower_bound(w);\n            if(j!=f.begin()&&len[std::prev(j)->second]>=len[i])continue;\n\
    \            if(j!=f.end()&&j->first==w&&len[j->second]>=len[i])continue;\n  \
    \          while(j!=f.end()&&len[j->second]<=len[i])j=f.erase(j);\n          \
    \  f.emplace_hint(j,w,i);\n        }\n        std::vector<int> ans;while(best>=0){ans.push_back(best);best=prev[best];}\n\
    \        std::reverse(ans.begin(),ans.end());return ans;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingTimeAndFareItinerary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingTimeAndFareItinerary.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <map>\n#include <iterator>\n\n\
    namespace eez::daily {\nstruct IncreasingTimeAndFareItinerary {\n    struct Road{int\
    \ from,to;std::int64_t weight;};\n    static std::vector<int> solve(int n,std::span<const\
    \ Road> e) {\n        using namespace transport_detail;check(n>=0);int m=size(e.size()),best=-1;\n\
    \        std::vector<std::map<std::int64_t,int>> frontier(n);std::vector<int>\
    \ len(m,1),prev(m,-1);\n        for(int i=0;i<m;++i){\n            auto [u,v,w]=e[i];check(0<=u&&u<n&&0<=v&&v<n);\n\
    \            auto p=frontier[u].lower_bound(w);\n            if(p!=frontier[u].begin()){prev[i]=std::prev(p)->second;len[i]=len[prev[i]]+1;}\n\
    \            if(best<0||len[best]<len[i])best=i;\n            auto &f=frontier[v];auto\
    \ j=f.lower_bound(w);\n            if(j!=f.begin()&&len[std::prev(j)->second]>=len[i])continue;\n\
    \            if(j!=f.end()&&j->first==w&&len[j->second]>=len[i])continue;\n  \
    \          while(j!=f.end()&&len[j->second]<=len[i])j=f.erase(j);\n          \
    \  f.emplace_hint(j,w,i);\n        }\n        std::vector<int> ans;while(best>=0){ans.push_back(best);best=prev[best];}\n\
    \        std::reverse(ans.begin(),ans.end());return ans;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IncreasingTimeAndFareItinerary.hpp
  requiredBy:
  - tests/sequence_transport/batch2_26.cpp
  - tests/sequence_transport/official2_26.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncreasingTimeAndFareItinerary.hpp
layout: document
title: "\u8FBA\u306E\u5165\u529B\u9806\u3068\u91CD\u307F\u304C\u3068\u3082\u306B\u72ED\
  \u7FA9\u5897\u52A0\u3059\u308B\u6700\u9577\u7D4C\u8DEF"
---

## 問題

有向道路が順に利用可能になる。一つの道順の中で道路の登場番号・重みの両方が厳密に増える最大移動回数と道路列を求める。

## API

`IncreasingTimeAndFareItinerary::solve(n, edges)`。`Road{from,to,weight}`（重みは符号付き 64 bit）の入力順を時刻とし、0 始まりの辺番号列を返す。同じ駅の再訪可、同重みは連続できない。

## 計算量

時間 $O(N+M\log(M+1))$、空間 $O(N+M)$。

## なぜ正しいか

各駅で終わる経路から、重みがより小さく長さが同じ以上のものに負ける状態を捨てる。非劣状態の長さは重みとともに増えるため、新辺より軽い最後の状態だけを延ばせばよい。重い側の支配された状態は一度だけ削除され、復元用の親は別配列に残る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IncreasingTimeAndFareItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=IncreasingTimeAndFareItinerary;
    const std::vector<P::Road> e{{0,1,5},{1,2,5},{1,0,8}};
    assert((P::solve(3,e)==std::vector<int>{0,2}));
}
~~~
{% endraw %}
