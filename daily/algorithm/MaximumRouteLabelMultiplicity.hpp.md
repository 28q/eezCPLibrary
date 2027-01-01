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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumRouteLabelMultiplicity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumRouteLabelMultiplicity.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumRouteLabelMultiplicity.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumRouteLabelMultiplicity.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MaximumRouteLabelMultiplicity.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct MaximumRouteLabelMultiplicity\
    \ {\n    static std::optional<int> value(const std::vector<int>& label,const std::vector<std::pair<int,int>>&\
    \ arc) {\n        using namespace transport_detail;int n=size(label.size());size(arc.size());std::vector<std::vector<int>>\
    \ out(n);std::vector<int> deg(n);\n        for(auto [u,v]:arc){check(u>=0&&u<n&&v>=0&&v<n);out[u].push_back(v);++deg[v];}\n\
    \        std::vector<int> order;for(int v=0;v<n;++v)if(!deg[v])order.push_back(v);\n\
    \        for(std::size_t i=0;i<order.size();++i)for(int u:out[order[i]])if(!--deg[u])order.push_back(u);\n\
    \        if(size(order.size())!=n)return std::nullopt;\n        auto colors=label;std::sort(colors.begin(),colors.end());colors.erase(std::unique(colors.begin(),colors.end()),colors.end());\n\
    \        int best=0;for(int c:colors){std::vector<int>d(n);for(int v:order){d[v]+=label[v]==c;best=std::max(best,d[v]);for(int\
    \ u:out[v])d[u]=std::max(d[u],d[v]);}}\n        return best;\n    }\n};\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumRouteLabelMultiplicity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumRouteLabelMultiplicity.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct MaximumRouteLabelMultiplicity {\n    static std::optional<int>\
    \ value(const std::vector<int>& label,const std::vector<std::pair<int,int>>& arc)\
    \ {\n        using namespace transport_detail;int n=size(label.size());size(arc.size());std::vector<std::vector<int>>\
    \ out(n);std::vector<int> deg(n);\n        for(auto [u,v]:arc){check(u>=0&&u<n&&v>=0&&v<n);out[u].push_back(v);++deg[v];}\n\
    \        std::vector<int> order;for(int v=0;v<n;++v)if(!deg[v])order.push_back(v);\n\
    \        for(std::size_t i=0;i<order.size();++i)for(int u:out[order[i]])if(!--deg[u])order.push_back(u);\n\
    \        if(size(order.size())!=n)return std::nullopt;\n        auto colors=label;std::sort(colors.begin(),colors.end());colors.erase(std::unique(colors.begin(),colors.end()),colors.end());\n\
    \        int best=0;for(int c:colors){std::vector<int>d(n);for(int v:order){d[v]+=label[v]==c;best=std::max(best,d[v]);for(int\
    \ u:out[v])d[u]=std::max(d[u],d[v]);}}\n        return best;\n    }\n};\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MaximumRouteLabelMultiplicity.hpp
  requiredBy:
  - tests/sequence_transport/batch2_36.cpp
  - tests/sequence_transport/official2_36.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumRouteLabelMultiplicity.hpp
layout: document
title: "\u6709\u5411\u30B0\u30E9\u30D5\u6B69\u9053\u306E\u540C\u4E00\u9802\u70B9\u30E9\
  \u30D9\u30EB\u6700\u5927\u51FA\u73FE\u6570"
---

## 問題

頂点に標識の付いた有向道路網に対し、どれか一種類の標識を通る回数が最多となる歩行の値を求める。閉路があれば上限なしとする。

## API

`MaximumRouteLabelMultiplicity::value(label,arcs)` は `optional<int>` を返す。標識の整数値に上下限はない。空グラフは 0、閉路があれば `nullopt`。

## 計算量

異なる標識数を $C$ として、時間 $O(N\log N+C(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

まず入次数により頂点を取り出し、全頂点を取り出せないなら閉路のどれかの標識を何度でも通れる。取り出せた場合は標識を一つ固定し、各頂点で終わる道のその標識の最多出現数をトポロジカル順に伝播する。標識ごとの配列を使い回す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumRouteLabelMultiplicity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> tag{8,4,8};
    std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    assert(MaximumRouteLabelMultiplicity::value(tag,e)==2);
}
~~~
{% endraw %}
