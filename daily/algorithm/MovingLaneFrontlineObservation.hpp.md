---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_33.cpp
    title: tests/sequence_transport/batch2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_33.cpp
    title: tests/sequence_transport/official2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MovingLaneFrontlineObservation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovingLaneFrontlineObservation.hpp
  bundledCode: "#line 2 \"daily/algorithm/MovingLaneFrontlineObservation.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/MovingLaneFrontlineObservation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MovingLaneFrontlineObservation.hpp\"\
    \n#include <set>\n#include <tuple>\n\nnamespace eez::daily {\nstruct MovingLaneFrontlineObservation\
    \ {\n    using U=std::uint64_t;struct Runner{std::uint32_t back;int depth;std::uint32_t\
    \ unit_time;};\n    static std::vector<int> visible(std::span<const Runner> runners){\n\
    \        using namespace transport_detail;int n=size(runners.size());std::set<int>depth;std::vector<std::tuple<U,bool,int>>events;\n\
    \        for(int i=0;i<n;++i){auto [b,z,r]=runners[i];check(b>0&&r>0&&depth.insert(z).second);events.emplace_back(U(b-1)*r,true,i);events.emplace_back(U(b)*r,false,i);}\n\
    \        std::sort(events.begin(),events.end());std::set<std::pair<int,int>> active;std::vector<bool>seen(n);\n\
    \        for(std::size_t j=0;j<events.size();){auto time=std::get<0>(events[j]);do{auto[t,start,i]=events[j++];(void)t;auto\
    \ key=std::pair{runners[i].depth,i};\n                if(start)active.insert(key);else\
    \ active.erase(key);}while(j<events.size()&&std::get<0>(events[j])==time);\n \
    \           if(j<events.size()&&!active.empty())seen[active.begin()->second]=true;}\n\
    \        std::vector<int> ans;for(int i=0;i<n;++i)if(seen[i])ans.push_back(i);\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovingLaneFrontlineObservation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MovingLaneFrontlineObservation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <set>\n#include <tuple>\n\nnamespace\
    \ eez::daily {\nstruct MovingLaneFrontlineObservation {\n    using U=std::uint64_t;struct\
    \ Runner{std::uint32_t back;int depth;std::uint32_t unit_time;};\n    static std::vector<int>\
    \ visible(std::span<const Runner> runners){\n        using namespace transport_detail;int\
    \ n=size(runners.size());std::set<int>depth;std::vector<std::tuple<U,bool,int>>events;\n\
    \        for(int i=0;i<n;++i){auto [b,z,r]=runners[i];check(b>0&&r>0&&depth.insert(z).second);events.emplace_back(U(b-1)*r,true,i);events.emplace_back(U(b)*r,false,i);}\n\
    \        std::sort(events.begin(),events.end());std::set<std::pair<int,int>> active;std::vector<bool>seen(n);\n\
    \        for(std::size_t j=0;j<events.size();){auto time=std::get<0>(events[j]);do{auto[t,start,i]=events[j++];(void)t;auto\
    \ key=std::pair{runners[i].depth,i};\n                if(start)active.insert(key);else\
    \ active.erase(key);}while(j<events.size()&&std::get<0>(events[j])==time);\n \
    \           if(j<events.size()&&!active.empty())seen[active.begin()->second]=true;}\n\
    \        std::vector<int> ans;for(int i=0;i<n;++i)if(seen[i])ans.push_back(i);\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MovingLaneFrontlineObservation.hpp
  requiredBy:
  - tests/sequence_transport/batch2_33.cpp
  - tests/sequence_transport/official2_33.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MovingLaneFrontlineObservation.hpp
layout: document
title: "\u6A2A\u5207\u308B\u8907\u6570\u8ECA\u7DDA\u306E\u79FB\u52D5\u533A\u9593\u3067\
  \u89B3\u6E2C\u7DDA\u306E\u6700\u524D\u5217\u306B\u51FA\u308B\u8ECA\u4E21"
---

## 問題

異なる車線の各車両は同じ長さ一の区間で、各自一定の速さで右に進む。固定観測線を通過している間に、正の時間だけ最も手前に見える車両の集合を求める。

## API

`visible(runners)`。`Runner{back,depth,unit_time}` の車両は $[-back,1-back]$ から右へ進む。`back` と一単位の所要時間は正の `uint32_t`、奥行き `depth` は相異なる。接する一瞬だけの目撃は数えない。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

車両が観測線を横切るのは時刻 $(back-1)r$ から $back\,r$。開始・終了時刻の間では観測線に重なる車両集合は一定で、奥行きが最小の一台だけが見える。同じ時刻の開始終了を全て処理してから次時刻までの最小を記録することで一瞬だけの接触を除く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MovingLaneFrontlineObservation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=MovingLaneFrontlineObservation;std::vector<P::Runner> a{{2,1,3},{3,2,3},{5,100,1}};
    auto v=P::visible(a);assert(v.size()==2 && v[1]==1);
}
~~~
{% endraw %}
