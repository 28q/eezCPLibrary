---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_23.cpp
    title: tests/sequence_transport/batch2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_23.cpp
    title: tests/sequence_transport/official2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronousLeafClosureRounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SynchronousLeafClosureRounds.hpp
  bundledCode: "#line 2 \"daily/algorithm/SynchronousLeafClosureRounds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronousLeafClosureRounds.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SynchronousLeafClosureRounds.hpp\"\
    \n\nnamespace eez::daily {\nclass SynchronousLeafClosureRounds{\n    std::vector<int>\
    \ surviving_;\npublic:\n    std::vector<int> round;\n    explicit SynchronousLeafClosureRounds(const\
    \ std::vector<int>& p){\n        using namespace transport_detail;Tree t(p);std::vector<int>\
    \ deg(t.n),q;round.assign(t.n,0);surviving_.assign(static_cast<std::size_t>(t.n)+1,0);surviving_[0]=t.n;\n\
    \        for(int v=0;v<t.n;++v){deg[v]=size(t.child[v].size())+(p[v]>=0);if(deg[v]<=1){round[v]=1;q.push_back(v);}}\n\
    \        for(std::size_t i=0;i<q.size();++i){int v=q[i];++surviving_[round[v]];auto\
    \ cut=[&](int u){if(u>=0 && !round[u] && --deg[u]<=1){round[u]=round[v]+1;q.push_back(u);}};\n\
    \            cut(p[v]);for(int u:t.child[v])cut(u);}\n        for(std::size_t\
    \ i=1;i<surviving_.size();++i)surviving_[i]=surviving_[i-1]-surviving_[i];\n \
    \   }\n    int remaining(std::uint64_t k) const{return k>=surviving_.size()?0:surviving_[static_cast<std::size_t>(k)];}\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SynchronousLeafClosureRounds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronousLeafClosureRounds.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nclass SynchronousLeafClosureRounds{\n\
    \    std::vector<int> surviving_;\npublic:\n    std::vector<int> round;\n    explicit\
    \ SynchronousLeafClosureRounds(const std::vector<int>& p){\n        using namespace\
    \ transport_detail;Tree t(p);std::vector<int> deg(t.n),q;round.assign(t.n,0);surviving_.assign(static_cast<std::size_t>(t.n)+1,0);surviving_[0]=t.n;\n\
    \        for(int v=0;v<t.n;++v){deg[v]=size(t.child[v].size())+(p[v]>=0);if(deg[v]<=1){round[v]=1;q.push_back(v);}}\n\
    \        for(std::size_t i=0;i<q.size();++i){int v=q[i];++surviving_[round[v]];auto\
    \ cut=[&](int u){if(u>=0 && !round[u] && --deg[u]<=1){round[u]=round[v]+1;q.push_back(u);}};\n\
    \            cut(p[v]);for(int u:t.child[v])cut(u);}\n        for(std::size_t\
    \ i=1;i<surviving_.size();++i)surviving_[i]=surviving_[i-1]-surviving_[i];\n \
    \   }\n    int remaining(std::uint64_t k) const{return k>=surviving_.size()?0:surviving_[static_cast<std::size_t>(k)];}\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SynchronousLeafClosureRounds.hpp
  requiredBy:
  - tests/sequence_transport/official2_23.cpp
  - tests/sequence_transport/batch2_23.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SynchronousLeafClosureRounds.hpp
layout: document
title: "\u6B21\u65701\u4EE5\u4E0B\u306E\u9802\u70B9\u3092\u540C\u6642\u524A\u9664\u3059\
  \u308B\u53CD\u5FA9\u306E\u5404\u9802\u70B9\u524A\u9664\u6642\u523B"
---

## 問題

木の各反復において残存グラフで次数 1 以下の頂点を全て同時に削除する。各頂点の削除時刻と、指定反復回数後の残存頂点数を求める。 各頂点の削除時刻と、指定回数の反復直後に残る頂点数。

## API

`SynchronousLeafClosureRounds index(parent)`。`index.round[v]` は 1 始まり。`index.remaining(k)` は $k$ ラウンド後の駅数。単独の駅も第 1 回に消える。

## 計算量

構築時間・空間 $O(N)$、1 問い合わせ $O(1)$。

## なぜ正しいか

最初の端駅を全て同じ第 1 回に入れる。現在回の端駅に隣接する道路を外し、新しく次数 1 以下になった駅は次の回に追加する。既に予定済みの駅は繰り返し加えず、同じ回に対する連鎖閉鎖を防ぐ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SynchronousLeafClosureRounds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    SynchronousLeafClosureRounds q({-1,0,1,2,3});
    assert(q.round[2]==3 && q.remaining(1)==3);
}
~~~
{% endraw %}
