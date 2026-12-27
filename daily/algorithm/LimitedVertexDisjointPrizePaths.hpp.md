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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedVertexDisjointPrizePaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedVertexDisjointPrizePaths.hpp
  bundledCode: "#line 2 \"daily/algorithm/LimitedVertexDisjointPrizePaths.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedVertexDisjointPrizePaths.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LimitedVertexDisjointPrizePaths.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\nstruct LimitedVertexDisjointPrizePaths\
    \ {\n    static std::int64_t solve(std::span<const int> p,std::span<const std::int32_t>\
    \ value,int k){\n        using namespace transport_detail;Tree t(p);check(p.size()==value.size()&&k>=0);k=std::min(k,t.n);if(!k)return\
    \ 0;\n        using S=std::int64_t;using Row=std::array<S,4>;using Tab=std::vector<Row>;\n\
    \        constexpr S no=std::numeric_limits<S>::min();const Row empty{no,no,no,no};std::vector<Tab>\
    \ dp(t.n);\n        for(auto i=t.order.rbegin();i!=t.order.rend();++i){int u=*i;Tab\
    \ a(2,empty);a[0][0]=0;a[1][1]=value[u];\n            for(int v:t.child[u]){auto\
    \ b=std::move(dp[v]);Tab f(std::min(std::size_t(k)+1,a.size()+b.size()-1),empty);\n\
    \                for(std::size_t x=0;x<a.size();++x)for(int h=0;h<4;++h)if(a[x][h]!=no)\n\
    \                    for(std::size_t y=0;y<b.size();++y)for(int j=0;j<4;++j)if(b[y][j]!=no){\n\
    \                        auto count=x+y;S z=a[x][h]+b[y][j];\n               \
    \         if(count<f.size())f[count][h]=std::max(f[count][h],z);\n           \
    \             if(h>0&&h<3&&j>0&&j<3&&count-1<f.size())f[count-1][h+1]=std::max(f[count-1][h+1],z);}\n\
    \                a=std::move(f);}dp[u]=std::move(a);}\n        S best=0;for(const\
    \ auto &r:dp[t.root])best=std::max(best,*std::max_element(r.begin(),r.end()));return\
    \ best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedVertexDisjointPrizePaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedVertexDisjointPrizePaths.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n\nnamespace eez::daily\
    \ {\nstruct LimitedVertexDisjointPrizePaths {\n    static std::int64_t solve(std::span<const\
    \ int> p,std::span<const std::int32_t> value,int k){\n        using namespace\
    \ transport_detail;Tree t(p);check(p.size()==value.size()&&k>=0);k=std::min(k,t.n);if(!k)return\
    \ 0;\n        using S=std::int64_t;using Row=std::array<S,4>;using Tab=std::vector<Row>;\n\
    \        constexpr S no=std::numeric_limits<S>::min();const Row empty{no,no,no,no};std::vector<Tab>\
    \ dp(t.n);\n        for(auto i=t.order.rbegin();i!=t.order.rend();++i){int u=*i;Tab\
    \ a(2,empty);a[0][0]=0;a[1][1]=value[u];\n            for(int v:t.child[u]){auto\
    \ b=std::move(dp[v]);Tab f(std::min(std::size_t(k)+1,a.size()+b.size()-1),empty);\n\
    \                for(std::size_t x=0;x<a.size();++x)for(int h=0;h<4;++h)if(a[x][h]!=no)\n\
    \                    for(std::size_t y=0;y<b.size();++y)for(int j=0;j<4;++j)if(b[y][j]!=no){\n\
    \                        auto count=x+y;S z=a[x][h]+b[y][j];\n               \
    \         if(count<f.size())f[count][h]=std::max(f[count][h],z);\n           \
    \             if(h>0&&h<3&&j>0&&j<3&&count-1<f.size())f[count-1][h+1]=std::max(f[count-1][h+1],z);}\n\
    \                a=std::move(f);}dp[u]=std::move(a);}\n        S best=0;for(const\
    \ auto &r:dp[t.root])best=std::max(best,*std::max_element(r.begin(),r.end()));return\
    \ best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LimitedVertexDisjointPrizePaths.hpp
  requiredBy:
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/official2_29.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LimitedVertexDisjointPrizePaths.hpp
layout: document
title: "\u91CD\u8907\u3057\u306A\u3044\u9AD8\u3005 K \u672C\u306E\u6728\u4E0A\u884C\
  \u7A0B\u3067\u56DE\u53CE\u3059\u308B\u99C5\u4FA1\u5024"
---

## 問題

駅に価値を持つ木から、共通駅のない単純路を高々 K 本選ぶ。通過する全駅の価値の総和の最大値を求める。

## API

`LimitedVertexDisjointPrizePaths::solve(parent, value, k)`。符号付き32 bitの駅価値。頂点一個の路も可。負の駅を避けて一つも選ばないこともできる。本数上限は小さい場合を想定。

## 計算量

$K=\min(k,N)$ に対して時間 $O(NK^2)$、空間 $O(NK)$。$k=0$ では入力確認のみ。

## なぜ正しいか

選んだ駅と使う辺が作る森の各点の次数を 2 以下にすれば、各成分は単純路（一点も可）。部分木の路数と、根の状態（未使用または次数 0,1,2）ごとの最大価値を持つ。親子辺を使う場合だけ二つの路を一本に併合し、両端の次数上限を守る。この二択であらゆる路集合を重複なく評価できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LimitedVertexDisjointPrizePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,0,0};const std::vector<std::int32_t> a{2,3,5,7};
    assert(LimitedVertexDisjointPrizePaths::solve(p,a,1)==14 && LimitedVertexDisjointPrizePaths::solve(p,a,2)==17);
}
~~~
{% endraw %}
