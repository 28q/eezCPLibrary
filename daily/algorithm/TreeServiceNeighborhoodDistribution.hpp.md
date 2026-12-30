---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeServiceNeighborhoodDistribution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeServiceNeighborhoodDistribution.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreeServiceNeighborhoodDistribution.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeServiceNeighborhoodDistribution.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreeServiceNeighborhoodDistribution.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\nstruct TreeServiceNeighborhoodDistribution\
    \ {\n    static std::vector<std::uint32_t> solve(std::span<const int> p,std::uint32_t\
    \ mod=1000000007){\n        using namespace transport_detail;Tree t(p);check(mod>0);using\
    \ Row=std::array<std::uint32_t,3>;using Tab=std::vector<Row>;\n        std::vector<Tab>\
    \ dp(t.n);for(auto i=t.order.rbegin();i!=t.order.rend();++i){int u=*i;Tab a(2);a[0][0]=a[1][2]=1%mod;\n\
    \            for(int v:t.child[u]){auto b=std::move(dp[v]);Tab f(a.size()+b.size()-1);\n\
    \                for(std::size_t x=0;x<a.size();++x)for(int h=0;h<3;++h)if(a[x][h])\n\
    \                    for(std::size_t y=0;y<b.size();++y)for(int j=0;j<3;++j)if(b[y][j]){\n\
    \                        int plus=(h==2&&j==0)||(j==2&&h==0),next=h==0&&j==2?1:h;\n\
    \                        auto &target=f[x+y+plus][next];target=static_cast<std::uint32_t>((target+U(a[x][h])*b[y][j])%mod);}\n\
    \                a=std::move(f);}\n            dp[u]=std::move(a);}\n        std::vector<std::uint32_t>\
    \ out;for(auto r:dp[t.root])out.push_back(static_cast<std::uint32_t>((U(r[0])+r[1]+r[2])%mod));return\
    \ out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeServiceNeighborhoodDistribution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreeServiceNeighborhoodDistribution.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n\nnamespace eez::daily\
    \ {\nstruct TreeServiceNeighborhoodDistribution {\n    static std::vector<std::uint32_t>\
    \ solve(std::span<const int> p,std::uint32_t mod=1000000007){\n        using namespace\
    \ transport_detail;Tree t(p);check(mod>0);using Row=std::array<std::uint32_t,3>;using\
    \ Tab=std::vector<Row>;\n        std::vector<Tab> dp(t.n);for(auto i=t.order.rbegin();i!=t.order.rend();++i){int\
    \ u=*i;Tab a(2);a[0][0]=a[1][2]=1%mod;\n            for(int v:t.child[u]){auto\
    \ b=std::move(dp[v]);Tab f(a.size()+b.size()-1);\n                for(std::size_t\
    \ x=0;x<a.size();++x)for(int h=0;h<3;++h)if(a[x][h])\n                    for(std::size_t\
    \ y=0;y<b.size();++y)for(int j=0;j<3;++j)if(b[y][j]){\n                      \
    \  int plus=(h==2&&j==0)||(j==2&&h==0),next=h==0&&j==2?1:h;\n                \
    \        auto &target=f[x+y+plus][next];target=static_cast<std::uint32_t>((target+U(a[x][h])*b[y][j])%mod);}\n\
    \                a=std::move(f);}\n            dp[u]=std::move(a);}\n        std::vector<std::uint32_t>\
    \ out;for(auto r:dp[t.root])out.push_back(static_cast<std::uint32_t>((U(r[0])+r[1]+r[2])%mod));return\
    \ out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreeServiceNeighborhoodDistribution.hpp
  requiredBy:
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/official2_29.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeServiceNeighborhoodDistribution.hpp
layout: document
title: "\u9078\u629E\u9802\u70B9\u3068\u96A3\u63A5\u9802\u70B9\u306B\u3088\u308B\u6728\
  \u306E\u652F\u914D\u9818\u57DF\u30B5\u30A4\u30BA\u5206\u5E03"
---

## 問題

木の各駅に拠点を置くか選ぶ。拠点自身かその隣に当たる駅がちょうど k 個になる拠点集合の個数を、全ての k について求める。

## API

`TreeServiceNeighborhoodDistribution::solve(parent,mod)`。根を `-1` とする親列と正の32 bit法。`result[k]` が k 駅の被覆に対応する。空の拠点集合も数える。

## 計算量

時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

部分木で、根が未被覆・子により被覆・根自身が拠点の三状態と被覆数を持つ。親子の表を併合すると、根が拠点ならまだ未被覆の子根が一つ増え、子根が拠点なら未被覆の親根が一つ増える。それ以外の覆われ方は変わらない。各駅対が初めて同じ表になる併合で一回ずつ計上できるため二乗時間。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeServiceNeighborhoodDistribution.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto d=TreeServiceNeighborhoodDistribution::solve(std::vector<int>{-1,0},100);
    assert((d==std::vector<std::uint32_t>{1,0,3}));
}
~~~
{% endraw %}
