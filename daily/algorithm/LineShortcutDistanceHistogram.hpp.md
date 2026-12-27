---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_30.cpp
    title: tests/sequence_transport/batch2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_30.cpp
    title: tests/sequence_transport/official2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LineShortcutDistanceHistogram.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineShortcutDistanceHistogram.hpp
  bundledCode: "#line 2 \"daily/algorithm/LineShortcutDistanceHistogram.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/LineShortcutDistanceHistogram.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LineShortcutDistanceHistogram.hpp\"\
    \n\nnamespace eez::daily {\nstruct LineShortcutDistanceHistogram {\n    using\
    \ I=std::int64_t;\n    static std::vector<I> solve(int n,int x,int y){\n     \
    \   using transport_detail::check;check(n>0&&x>=0&&y>=0&&x<n&&y<n);if(x>y)std::swap(x,y);\n\
    \        std::vector<I> out(n),delta(std::size_t(n)+1);if(y-x<=1){for(int d=1;d<n;++d)out[d]=n-d;return\
    \ out;}\n        const int a=x,b=n-1-y,c=y-x+1;\n        for(int d=1;d<n;++d){out[d]=I(std::max(0,a-d))+std::max(0,b-d);\n\
    \            if(d<=(c-1)/2)out[d]+=c;else if(c%2==0&&d==c/2)out[d]+=c/2;}\n  \
    \      auto add=[&](int l,int r,I k){if(l<=r){delta[l]+=k;delta[std::size_t(r)+1]-=k;}};\n\
    \        for(int len:{a,b})for(int i=1;i<=len;++i){add(i,i,1);add(i+1,i+(c-1)/2,2);if(c%2==0)add(i+c/2,i+c/2,1);}\n\
    \        if(b)for(int i=1;i<=a;++i)add(i+2,i+b+1,1);\n        I s=0;for(int i=1;i<n;++i){s+=delta[i];out[i]+=s;}\n\
    \        return out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineShortcutDistanceHistogram.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineShortcutDistanceHistogram.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct LineShortcutDistanceHistogram\
    \ {\n    using I=std::int64_t;\n    static std::vector<I> solve(int n,int x,int\
    \ y){\n        using transport_detail::check;check(n>0&&x>=0&&y>=0&&x<n&&y<n);if(x>y)std::swap(x,y);\n\
    \        std::vector<I> out(n),delta(std::size_t(n)+1);if(y-x<=1){for(int d=1;d<n;++d)out[d]=n-d;return\
    \ out;}\n        const int a=x,b=n-1-y,c=y-x+1;\n        for(int d=1;d<n;++d){out[d]=I(std::max(0,a-d))+std::max(0,b-d);\n\
    \            if(d<=(c-1)/2)out[d]+=c;else if(c%2==0&&d==c/2)out[d]+=c/2;}\n  \
    \      auto add=[&](int l,int r,I k){if(l<=r){delta[l]+=k;delta[std::size_t(r)+1]-=k;}};\n\
    \        for(int len:{a,b})for(int i=1;i<=len;++i){add(i,i,1);add(i+1,i+(c-1)/2,2);if(c%2==0)add(i+c/2,i+c/2,1);}\n\
    \        if(b)for(int i=1;i<=a;++i)add(i+2,i+b+1,1);\n        I s=0;for(int i=1;i<n;++i){s+=delta[i];out[i]+=s;}\n\
    \        return out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LineShortcutDistanceHistogram.hpp
  requiredBy:
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/official2_30.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LineShortcutDistanceHistogram.hpp
layout: document
title: "\u4E00\u672C\u9053\u306B\u8FD1\u9053\u3092\u4E00\u672C\u52A0\u3048\u305F\u5168\
  \u99C5\u5BFE\u306E\u8DDD\u96E2\u5206\u5E03"
---

## 問題

$N$ 駅の一本道に二駅を結ぶ無向の近道を一本追加する。各距離 $d$ について最短距離が $d$ の順序なし駅対数を求める。

## API

`solve(n,x,y)` は 0 始まりの駅 `x,y` に近道を付け、長さ $N$ の頻度列を返す。`a[0]=0`。自己ループ・既存辺に平行な近道でも可。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

近道の両端の間は閉路、それより左右は二本の腕になる。駅対を同じ腕、閉路内、腕と閉路、異なる腕の四群に分ける。腕の各駅から閉路へは、距離の連続区間に各二駅（始点と偶数閉路の対蹠点だけ一駅）が入る。反対の腕へも近道を経由して距離は一ずつ増えるので、どちらも差分配列で区間加算できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineShortcutDistanceHistogram.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=LineShortcutDistanceHistogram::solve(5,1,3);
    assert(a[1]==5 && a[2]==4 && a[3]==1);
}
~~~
{% endraw %}
