---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_07.cpp
    title: tests/sequence_transport/batch2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_07.cpp
    title: tests/sequence_transport/official2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingViewJumps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingViewJumps.hpp
  bundledCode: "#line 2 \"daily/algorithm/DescendingViewJumps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingViewJumps.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DescendingViewJumps.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\ninline std::vector<int> descending_view_jumps(std::span<const\
    \ int>a,int limit){\n    using namespace transport_detail;int n=size(a.size());check(limit>=0);std::vector<int>left(n),right(n),stack,ids(n),dp(n);\n\
    \    for(int i=0;i<n;++i){while(!stack.empty()&&a[stack.back()]<a[i])stack.pop_back();left[i]=stack.empty()?0:stack.back()+1;stack.push_back(i);}\n\
    \    stack.clear();for(int i=n-1;i>=0;--i){while(!stack.empty()&&a[stack.back()]<a[i])stack.pop_back();right[i]=stack.empty()?n:stack.back();stack.push_back(i);}\n\
    \    std::iota(ids.begin(),ids.end(),0);std::sort(ids.begin(),ids.end(),[&](int\
    \ x,int y){return a[x]<a[y];});\n    std::vector<int>st(std::size_t(n)*2);auto\
    \ query=[&](int l,int r){int best=0;std::size_t x=std::size_t(n)+l,y=std::size_t(n)+r;\n\
    \        while(x<y){if(x&1)best=std::max(best,st[x++]);if(y&1)best=std::max(best,st[--y]);x/=2;y/=2;}return\
    \ best;};\n    auto put=[&](int i,int val){std::size_t x=std::size_t(n)+i;st[x]=val;while(x>1){x/=2;st[x]=std::max(st[2*x],st[2*x+1]);}};\n\
    \    for(int j=0;j<n;){int end=j+1;while(end<n&&a[ids[end]]==a[ids[j]])++end;for(int\
    \ k=j;k<end;++k){int i=ids[k];\n            int lo=std::max(left[i],i-limit),hi=int(std::min<std::int64_t>(right[i],std::int64_t(i)+limit+1));dp[i]=1+query(lo,hi);}\n\
    \        for(int k=j;k<end;++k)put(ids[k],dp[ids[k]]);\n        j=end;}\n    return\
    \ dp;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingViewJumps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingViewJumps.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> descending_view_jumps(std::span<const int>a,int limit){\n\
    \    using namespace transport_detail;int n=size(a.size());check(limit>=0);std::vector<int>left(n),right(n),stack,ids(n),dp(n);\n\
    \    for(int i=0;i<n;++i){while(!stack.empty()&&a[stack.back()]<a[i])stack.pop_back();left[i]=stack.empty()?0:stack.back()+1;stack.push_back(i);}\n\
    \    stack.clear();for(int i=n-1;i>=0;--i){while(!stack.empty()&&a[stack.back()]<a[i])stack.pop_back();right[i]=stack.empty()?n:stack.back();stack.push_back(i);}\n\
    \    std::iota(ids.begin(),ids.end(),0);std::sort(ids.begin(),ids.end(),[&](int\
    \ x,int y){return a[x]<a[y];});\n    std::vector<int>st(std::size_t(n)*2);auto\
    \ query=[&](int l,int r){int best=0;std::size_t x=std::size_t(n)+l,y=std::size_t(n)+r;\n\
    \        while(x<y){if(x&1)best=std::max(best,st[x++]);if(y&1)best=std::max(best,st[--y]);x/=2;y/=2;}return\
    \ best;};\n    auto put=[&](int i,int val){std::size_t x=std::size_t(n)+i;st[x]=val;while(x>1){x/=2;st[x]=std::max(st[2*x],st[2*x+1]);}};\n\
    \    for(int j=0;j<n;){int end=j+1;while(end<n&&a[ids[end]]==a[ids[j]])++end;for(int\
    \ k=j;k<end;++k){int i=ids[k];\n            int lo=std::max(left[i],i-limit),hi=int(std::min<std::int64_t>(right[i],std::int64_t(i)+limit+1));dp[i]=1+query(lo,hi);}\n\
    \        for(int k=j;k<end;++k)put(ids[k],dp[ids[k]]);\n        j=end;}\n    return\
    \ dp;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DescendingViewJumps.hpp
  requiredBy:
  - tests/sequence_transport/batch2_07.cpp
  - tests/sequence_transport/official2_07.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DescendingViewJumps.hpp
layout: document
title: "\u3088\u308A\u9AD8\u3044\u969C\u5BB3\u306B\u906E\u3089\u308C\u305A\u4F4E\u3044\
  \u5730\u70B9\u3078\u8DF3\u3093\u3067\u6700\u591A\u5730\u70B9\u3092\u8A2A\u308C\u308B"
---

## 問題

距離上限内で現在地より低い地点に跳び、途中に現在以上の高さがあってはならない。各始点の最多訪問数を求める。

## API

`descending_view_jumps(height,limit)`。各位置から、距離 `limit` 以内で、現在以上の障壁を飛び越えない低い位置へ移る。訪問数は出発位置を含み、`limit=0` なら全要素 1。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

両側で最初に現れる現在以上の高さを単調スタックで求める。これらの障壁内で距離上限を満たす区間からだけ跳べる。低い高さを先に処理すれば、範囲最大 DP の値に 1 を足した数が答え。等高点は同じグループとして後から登録する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DescendingViewJumps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>h{6,4,14,6,8,13,9,7,10,6,12};auto x=descending_view_jumps(h,2);
    assert(*std::max_element(x.begin(),x.end())==4);
}
~~~
{% endraw %}
