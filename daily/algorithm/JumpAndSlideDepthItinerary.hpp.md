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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/JumpAndSlideDepthItinerary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JumpAndSlideDepthItinerary.hpp
  bundledCode: "#line 2 \"daily/algorithm/JumpAndSlideDepthItinerary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/JumpAndSlideDepthItinerary.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/JumpAndSlideDepthItinerary.hpp\"\
    \n#include <set>\n#include <optional>\n\nnamespace eez::daily {\nstruct JumpAndSlideDepthItinerary\
    \ {\n    static std::optional<std::vector<int>> shortest(const std::vector<int>&\
    \ up,const std::vector<int>& slip) {\n        using namespace transport_detail;check(up.size()==slip.size()&&!up.empty());int\
    \ n=size(up.size())-1;\n        std::set<int> unseen;for(int i=0;i<=n;++i){check(0<=up[i]&&up[i]<=i&&0<=slip[i]&&slip[i]<=n-i);unseen.insert(i);}check(slip[0]==0);\n\
    \        std::vector<int> from(n+1,-1),landing(n+1),q{n};from[n]=n;\n        for(std::size_t\
    \ i=0;i<q.size()&&from[0]<0;++i){int v=q[i];auto it=unseen.lower_bound(v-up[v]);\n\
    \            while(it!=unseen.end()&&*it<=v){int j=*it;it=unseen.erase(it);int\
    \ u=j+slip[j];if(from[u]<0){from[u]=v;landing[u]=j;q.push_back(u);}}}\n      \
    \  if(from[0]<0)return std::nullopt;\n        std::vector<int> path;for(int v=0;v!=n;v=from[v])path.push_back(landing[v]);\n\
    \        std::reverse(path.begin(),path.end());return path;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JumpAndSlideDepthItinerary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/JumpAndSlideDepthItinerary.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <set>\n#include <optional>\n\n\
    namespace eez::daily {\nstruct JumpAndSlideDepthItinerary {\n    static std::optional<std::vector<int>>\
    \ shortest(const std::vector<int>& up,const std::vector<int>& slip) {\n      \
    \  using namespace transport_detail;check(up.size()==slip.size()&&!up.empty());int\
    \ n=size(up.size())-1;\n        std::set<int> unseen;for(int i=0;i<=n;++i){check(0<=up[i]&&up[i]<=i&&0<=slip[i]&&slip[i]<=n-i);unseen.insert(i);}check(slip[0]==0);\n\
    \        std::vector<int> from(n+1,-1),landing(n+1),q{n};from[n]=n;\n        for(std::size_t\
    \ i=0;i<q.size()&&from[0]<0;++i){int v=q[i];auto it=unseen.lower_bound(v-up[v]);\n\
    \            while(it!=unseen.end()&&*it<=v){int j=*it;it=unseen.erase(it);int\
    \ u=j+slip[j];if(from[u]<0){from[u]=v;landing[u]=j;q.push_back(u);}}}\n      \
    \  if(from[0]<0)return std::nullopt;\n        std::vector<int> path;for(int v=0;v!=n;v=from[v])path.push_back(landing[v]);\n\
    \        std::reverse(path.begin(),path.end());return path;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/JumpAndSlideDepthItinerary.hpp
  requiredBy:
  - tests/sequence_transport/batch2_36.cpp
  - tests/sequence_transport/official2_36.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/JumpAndSlideDepthItinerary.hpp
layout: document
title: "\u4F4D\u7F6E\u5225\u306E\u8DF3\u8E8D\u5E45\u3068\u7740\u5730\u5F8C\u5F37\u5236\
  \u9077\u79FB\u306E\u6700\u77ED\u5230\u9054\u56DE\u6570"
---

## 問題

深さごとに上へ跳べる距離と着地後に滑り戻る距離が与えられる。底から地表までの最少跳躍数と、その着地点列を求める。

## API

`JumpAndSlideDepthItinerary::shortest(up,slip)` は `optional<vector<int>>` を返す。各配列は深さ $0,\ldots,N$ を添字とし、地表 `0` の両値は 0。深さ $i$ から $[i-up_i,i]$ に着地し、その深さ $j$ から $slip_j$ だけ下る。出力は滑る前の深さ列。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

滑り終えた深さを状態とする幅優先探索を行う。未展開の着地点を順序集合に持ち、跳べる区間内の着地点だけを取り除いて展開する。着地点ごとの滑り先は一定で最初の発見が最短なので、以降に同じ着地点を試す必要はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/JumpAndSlideDepthItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> up{0,0,2,2},slip{0,1,1,0};
    auto p=JumpAndSlideDepthItinerary::shortest(up,slip);
    assert(p && *p==std::vector<int>({1,0}));
}
~~~
{% endraw %}
