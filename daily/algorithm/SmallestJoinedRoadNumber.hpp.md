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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SmallestJoinedRoadNumber.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallestJoinedRoadNumber.hpp
  bundledCode: "#line 2 \"daily/algorithm/SmallestJoinedRoadNumber.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SmallestJoinedRoadNumber.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SmallestJoinedRoadNumber.hpp\"\
    \n#include <array>\n#include <queue>\n#include <string>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct SmallestJoinedRoadNumber {\n    struct Value{int\
    \ digits=-1;std::uint32_t residue=0;};\n    static std::vector<Value> solve(int\
    \ n,std::span<const std::pair<int,int>> roads,int s,std::uint32_t mod){\n    \
    \    using namespace transport_detail;check(0<=s&&s<n&&mod);int m=size(roads.size());\n\
    \        std::vector<std::vector<std::pair<int,int>>>g(n);\n        for(int i=0;i<m;++i){auto\
    \ [a,b]=roads[i];check(0<=a&&a<n&&0<=b&&b<n);\n            auto digits=std::to_string(i+1);auto\
    \ link=[&](int u,int v){\n                for(std::size_t j=0;j<digits.size();++j){int\
    \ x=v;if(j+1<digits.size()){\n                        check(g.size()<static_cast<std::size_t>(std::numeric_limits<int>::max()));x=size(g.size());g.emplace_back();}\n\
    \                    g[u].emplace_back(x,digits[j]-'0');u=x;}\n            };link(a,b);link(b,a);\n\
    \        }\n        std::vector<Value> val(g.size());val[s]={0,0};std::queue<std::vector<int>>\
    \ q;q.push({s});\n        while(!q.empty()){\n            auto group=std::move(q.front());q.pop();Value\
    \ old=val[group.front()];std::array<std::vector<int>,10> bucket;\n           \
    \ for(int u:group)for(auto [v,d]:g[u])if(val[v].digits<0)bucket[d].push_back(v);\n\
    \            for(int d=0;d<10;++d){std::vector<int> fresh;\n                for(int\
    \ v:bucket[d])if(val[v].digits<0){\n                    val[v]={old.digits+1,static_cast<std::uint32_t>((U(old.residue)*10+d)%mod)};fresh.push_back(v);}\n\
    \                if(!fresh.empty())q.push(std::move(fresh));\n            }\n\
    \        }\n        val.resize(n);return val;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallestJoinedRoadNumber.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SmallestJoinedRoadNumber.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <queue>\n#include\
    \ <string>\n#include <utility>\n\nnamespace eez::daily {\nstruct SmallestJoinedRoadNumber\
    \ {\n    struct Value{int digits=-1;std::uint32_t residue=0;};\n    static std::vector<Value>\
    \ solve(int n,std::span<const std::pair<int,int>> roads,int s,std::uint32_t mod){\n\
    \        using namespace transport_detail;check(0<=s&&s<n&&mod);int m=size(roads.size());\n\
    \        std::vector<std::vector<std::pair<int,int>>>g(n);\n        for(int i=0;i<m;++i){auto\
    \ [a,b]=roads[i];check(0<=a&&a<n&&0<=b&&b<n);\n            auto digits=std::to_string(i+1);auto\
    \ link=[&](int u,int v){\n                for(std::size_t j=0;j<digits.size();++j){int\
    \ x=v;if(j+1<digits.size()){\n                        check(g.size()<static_cast<std::size_t>(std::numeric_limits<int>::max()));x=size(g.size());g.emplace_back();}\n\
    \                    g[u].emplace_back(x,digits[j]-'0');u=x;}\n            };link(a,b);link(b,a);\n\
    \        }\n        std::vector<Value> val(g.size());val[s]={0,0};std::queue<std::vector<int>>\
    \ q;q.push({s});\n        while(!q.empty()){\n            auto group=std::move(q.front());q.pop();Value\
    \ old=val[group.front()];std::array<std::vector<int>,10> bucket;\n           \
    \ for(int u:group)for(auto [v,d]:g[u])if(val[v].digits<0)bucket[d].push_back(v);\n\
    \            for(int d=0;d<10;++d){std::vector<int> fresh;\n                for(int\
    \ v:bucket[d])if(val[v].digits<0){\n                    val[v]={old.digits+1,static_cast<std::uint32_t>((U(old.residue)*10+d)%mod)};fresh.push_back(v);}\n\
    \                if(!fresh.empty())q.push(std::move(fresh));\n            }\n\
    \        }\n        val.resize(n);return val;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SmallestJoinedRoadNumber.hpp
  requiredBy:
  - tests/sequence_transport/official2_26.cpp
  - tests/sequence_transport/batch2_26.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SmallestJoinedRoadNumber.hpp
layout: document
title: "\u8FBA\u30E9\u30D9\u30EB\u3092\u9023\u7D50\u3057\u305F\u6574\u6570\u306E\u6700\
  \u5C0F\u5024\u3092\u9054\u6210\u3059\u308B\u7D4C\u8DEF"
---

## 問題

無向道路を順に 1 から番号付けする。各駅への道路番号の十進連結が数として最小になる旅程について、値の剰余と桁数を求める。

## API

`SmallestJoinedRoadNumber::solve(n, roads, s, mod)`。駅は 0 始まり、両方向共通の道路番号は入力順の 1,2,…。`Value{digits,residue}`。始点は `{0,0}`、到達不能は `digits==-1`。`mod` は正の 32 bit 整数。

## 計算量

道路番号の桁数の総和を $D$ とすると、時間・空間 $O(N+D)$。

## なぜ正しいか

各道路を数字一桁ごとの有向鎖二本に展開する。先頭が 0 でないため数の順序はまず桁数、その次に辞書順となる。同じ数字列を持つ頂点集合ごとに BFS キューを分け、次の数字 0 から 9 の順に子集合を作れば、各点の初回確定が最小整数の経路になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SmallestJoinedRoadNumber.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    auto r=SmallestJoinedRoadNumber::solve(3,e,0,11);
    assert(r[2].digits==2 && r[2].residue==1);
}
~~~
{% endraw %}
