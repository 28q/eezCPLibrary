---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_32.cpp
    title: tests/sequence_transport/batch2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_32.cpp
    title: tests/sequence_transport/official2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteSingleRoadAdditions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BipartiteSingleRoadAdditions.hpp
  bundledCode: "#line 2 \"daily/algorithm/BipartiteSingleRoadAdditions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteSingleRoadAdditions.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BipartiteSingleRoadAdditions.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct BipartiteSingleRoadAdditions\
    \ {\n    using Edge=std::pair<int,int>;using I=std::int64_t;\n    static I count(int\
    \ n,std::span<const Edge> edges){\n        using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);std::vector<Edge> e;\n        for(auto [a,b]:edges){check(0<=a&&a<n&&0<=b&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);if(a>b)std::swap(a,b);e.emplace_back(a,b);}\n\
    \        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());std::vector<int>\
    \ color(n,-1);\n        auto pairs=[](I x){return x*(x-1)/2;};I ans=pairs(n)-I(e.size());for(int\
    \ s=0;s<n;++s)if(color[s]<0){int ct[2]={0,0};color[s]=0;std::vector<int>q{s};\n\
    \            for(std::size_t j=0;j<q.size();++j){int v=q[j];++ct[color[v]];for(int\
    \ u:g[v]){if(color[u]==color[v])return 0;if(color[u]<0){color[u]=color[v]^1;q.push_back(u);}}}\n\
    \            ans-=pairs(ct[0])+pairs(ct[1]);}\n        return ans;\n    }\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BipartiteSingleRoadAdditions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteSingleRoadAdditions.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct BipartiteSingleRoadAdditions {\n    using Edge=std::pair<int,int>;using\
    \ I=std::int64_t;\n    static I count(int n,std::span<const Edge> edges){\n  \
    \      using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);std::vector<Edge> e;\n        for(auto [a,b]:edges){check(0<=a&&a<n&&0<=b&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);if(a>b)std::swap(a,b);e.emplace_back(a,b);}\n\
    \        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());std::vector<int>\
    \ color(n,-1);\n        auto pairs=[](I x){return x*(x-1)/2;};I ans=pairs(n)-I(e.size());for(int\
    \ s=0;s<n;++s)if(color[s]<0){int ct[2]={0,0};color[s]=0;std::vector<int>q{s};\n\
    \            for(std::size_t j=0;j<q.size();++j){int v=q[j];++ct[color[v]];for(int\
    \ u:g[v]){if(color[u]==color[v])return 0;if(color[u]<0){color[u]=color[v]^1;q.push_back(u);}}}\n\
    \            ans-=pairs(ct[0])+pairs(ct[1]);}\n        return ans;\n    }\n};\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BipartiteSingleRoadAdditions.hpp
  requiredBy:
  - tests/sequence_transport/official2_32.cpp
  - tests/sequence_transport/batch2_32.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BipartiteSingleRoadAdditions.hpp
layout: document
title: "\u4E8C\u90E8\u6027\u3092\u4FDD\u3063\u3066\u4E00\u672C\u3060\u3051\u65B0\u8A2D\
  \u3067\u304D\u308B\u9053\u8DEF\u306E\u672C\u6570"
---

## 問題

単純無向グラフが与えられる。存在しない一本を追加した後も二部グラフであるような順序なし頂点対の数を求める。

## API

`count(n, edges)`。単純無向グラフを 0 始まりで渡す。もとの網が二部でない場合は 0。重複辺と自己辺は入力エラー。

## 計算量

時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

同じ成分で同じ二部色を結ぶと奇閉路が生じるため、その組は不可。異なる成分では片方の彩色を反転でき、二部性を保つ。全頂点対から既存辺と、各成分の各色クラス内の対の数を引く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BipartiteSingleRoadAdditions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<BipartiteSingleRoadAdditions::Edge> e{{0,1},{1,2}};
    assert(BipartiteSingleRoadAdditions::count(4,e)==3);
}
~~~
{% endraw %}
