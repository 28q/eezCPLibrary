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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingPhaseParticlePairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingPhaseParticlePairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingPhaseParticlePairs.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingPhaseParticlePairs.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AlternatingPhaseParticlePairs.hpp\"\
    \n#include <queue>\n#include <tuple>\n#include <functional>\n\nnamespace eez::daily\
    \ {\nstruct AlternatingPhaseParticlePairs {\n    using U=std::uint64_t;\n    static\
    \ std::vector<U> rounds(std::span<const U> p,std::span<const std::uint32_t> speed){\n\
    \        using namespace transport_detail;int n=size(p.size());check(n%2==0&&p.size()==speed.size());std::vector<int>prev(n),next(n);std::vector<U>ans(n);\n\
    \        for(int i=0;i<n;++i){check(speed[i]>0&&p[i]<=1000000000000000000ULL&&(!i||p[i]>p[i-1]));prev[i]=i-1;next[i]=i+1;}\n\
    \        using Item=std::tuple<U,int,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>q;\n\
    \        auto push=[&](int a,int b){if(a<0||b>=n)return;U gap=p[b]-p[a],v=U(speed[a])+speed[b];U\
    \ d=gap/v+(gap%v!=0);q.emplace(2*d-(a%2==0),a,b);};\n        for(int i=1;i<n;++i)push(i-1,i);\n\
    \        while(!q.empty()){auto [t,a,b]=q.top();q.pop();if(ans[a]||ans[b]||next[a]!=b)continue;\n\
    \            ans[a]=ans[b]=t;int l=prev[a],r=next[b];if(l>=0)next[l]=r;if(r<n)prev[r]=l;push(l,r);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingPhaseParticlePairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingPhaseParticlePairs.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <tuple>\n#include\
    \ <functional>\n\nnamespace eez::daily {\nstruct AlternatingPhaseParticlePairs\
    \ {\n    using U=std::uint64_t;\n    static std::vector<U> rounds(std::span<const\
    \ U> p,std::span<const std::uint32_t> speed){\n        using namespace transport_detail;int\
    \ n=size(p.size());check(n%2==0&&p.size()==speed.size());std::vector<int>prev(n),next(n);std::vector<U>ans(n);\n\
    \        for(int i=0;i<n;++i){check(speed[i]>0&&p[i]<=1000000000000000000ULL&&(!i||p[i]>p[i-1]));prev[i]=i-1;next[i]=i+1;}\n\
    \        using Item=std::tuple<U,int,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>q;\n\
    \        auto push=[&](int a,int b){if(a<0||b>=n)return;U gap=p[b]-p[a],v=U(speed[a])+speed[b];U\
    \ d=gap/v+(gap%v!=0);q.emplace(2*d-(a%2==0),a,b);};\n        for(int i=1;i<n;++i)push(i-1,i);\n\
    \        while(!q.empty()){auto [t,a,b]=q.top();q.pop();if(ans[a]||ans[b]||next[a]!=b)continue;\n\
    \            ans[a]=ans[b]=t;int l=prev[a],r=next[b];if(l>=0)next[l]=r;if(r<n)prev[r]=l;push(l,r);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AlternatingPhaseParticlePairs.hpp
  requiredBy:
  - tests/sequence_transport/batch2_33.cpp
  - tests/sequence_transport/official2_33.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingPhaseParticlePairs.hpp
layout: document
title: "\u7B49\u5DEE\u7684\u306A\u5411\u304D\u53CD\u8EE2\u533A\u9593\u3092\u6301\u3064\
  \u4E00\u6B21\u5143\u70B9\u5217\u306E\u885D\u7A81\u6D88\u6EC5\u306E\u89B3\u6E2C\u756A\
  \u53F7"
---

## 問題

偶数個の点が昇順座標に並び、初期の移動向きは右・左の交互。全点は長さ1,2,3,…の各時間区間の末尾で向きを反転し、衝突した二点は消える。各点が消滅した最初の観測番号を求める。 各点の消滅観測番号を返す。

## API

`rounds(position,speed)`。非空でなくてもよい偶数個の駒を座標昇順に渡す。座標は $10^{18}$ 以下、速さは正の `uint32_t`。観測は時刻 $1,3,6,10,\ldots$。出力は時刻そのものではなく何回目の観測で既に消えているか。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

反転のたびの共通変位係数は $1,-1,2,-2,\ldots$。向かい合う向きの隣接対では、座標差を速度和で切り上げて $d$ とすると、左が最初に右向きなら $2d-1$ 回目、左向きなら $2d$ 回目の観測までに出会う。一対を消すと残る駒は再び交互になる。隣接対だけを優先キューで処理し、新たな隣人を追加する。同じラウンドに一駒の両隣が候補になることはない（偶奇が異なる）。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingPhaseParticlePairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> x{1,11};std::vector<std::uint32_t>s{1,1};
    assert(AlternatingPhaseParticlePairs::rounds(x,s)[0]==9);
}
~~~
{% endraw %}
