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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicSuccessorWalkPrize.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicSuccessorWalkPrize.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicSuccessorWalkPrize.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicSuccessorWalkPrize.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CyclicSuccessorWalkPrize.hpp\"\
    \n#include <deque>\n\nnamespace eez::daily {\nstruct CyclicSuccessorWalkPrize\
    \ {\n    using I=std::int64_t;\n    static I solve(std::span<const int> p,std::span<const\
    \ std::int32_t> value,std::uint32_t k){\n        using namespace transport_detail;int\
    \ n=size(p.size());check(n>0&&p.size()==value.size()&&k>0);\n        std::vector<int>\
    \ cnt(n);for(int v:p){check(v>=0&&v<n&&cnt[v]==0);cnt[v]=1;}\n        std::vector<bool>\
    \ seen(n);I ans=std::numeric_limits<I>::min();\n        for(int s=0;s<n;++s)if(!seen[s]){std::vector<I>\
    \ a;I sum=0;for(int v=s;!seen[v];v=p[v]){seen[v]=true;a.push_back(value[v]);sum+=value[v];}\n\
    \            const auto l=a.size();std::vector<I> pre(l*2+1);for(std::size_t i=0;i<l*2;++i)pre[i+1]=pre[i]+a[i%l];\n\
    \            auto best=[&](std::size_t cap){I res=std::numeric_limits<I>::min();std::deque<std::size_t>\
    \ q;\n                for(std::size_t j=1;j<l+cap;++j){auto i=j-1;if(i<l){while(!q.empty()&&pre[q.back()]>=pre[i])q.pop_back();q.push_back(i);}\n\
    \                    while(!q.empty()&&q.front()+cap<j)q.pop_front();\n      \
    \              if(!q.empty())res=std::max(res,pre[j]-pre[q.front()]);}\n     \
    \   return res;};\n            auto q=I(k/l);auto r=k%l;if(q==0||sum<=0){ans=std::max(ans,best(std::min<std::size_t>(k,l)));continue;}\n\
    \            auto tail=r?std::max<I>(0,best(r)):0;ans=std::max({ans,q*sum+tail,(q-1)*sum+best(l)});\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicSuccessorWalkPrize.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicSuccessorWalkPrize.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\n\nnamespace eez::daily\
    \ {\nstruct CyclicSuccessorWalkPrize {\n    using I=std::int64_t;\n    static\
    \ I solve(std::span<const int> p,std::span<const std::int32_t> value,std::uint32_t\
    \ k){\n        using namespace transport_detail;int n=size(p.size());check(n>0&&p.size()==value.size()&&k>0);\n\
    \        std::vector<int> cnt(n);for(int v:p){check(v>=0&&v<n&&cnt[v]==0);cnt[v]=1;}\n\
    \        std::vector<bool> seen(n);I ans=std::numeric_limits<I>::min();\n    \
    \    for(int s=0;s<n;++s)if(!seen[s]){std::vector<I> a;I sum=0;for(int v=s;!seen[v];v=p[v]){seen[v]=true;a.push_back(value[v]);sum+=value[v];}\n\
    \            const auto l=a.size();std::vector<I> pre(l*2+1);for(std::size_t i=0;i<l*2;++i)pre[i+1]=pre[i]+a[i%l];\n\
    \            auto best=[&](std::size_t cap){I res=std::numeric_limits<I>::min();std::deque<std::size_t>\
    \ q;\n                for(std::size_t j=1;j<l+cap;++j){auto i=j-1;if(i<l){while(!q.empty()&&pre[q.back()]>=pre[i])q.pop_back();q.push_back(i);}\n\
    \                    while(!q.empty()&&q.front()+cap<j)q.pop_front();\n      \
    \              if(!q.empty())res=std::max(res,pre[j]-pre[q.front()]);}\n     \
    \   return res;};\n            auto q=I(k/l);auto r=k%l;if(q==0||sum<=0){ans=std::max(ans,best(std::min<std::size_t>(k,l)));continue;}\n\
    \            auto tail=r?std::max<I>(0,best(r)):0;ans=std::max({ans,q*sum+tail,(q-1)*sum+best(l)});\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CyclicSuccessorWalkPrize.hpp
  requiredBy:
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/official2_30.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicSuccessorWalkPrize.hpp
layout: document
title: "\u9806\u5217\u306E\u5F8C\u7D9A\u9077\u79FB\u306E\u6307\u5B9A\u6B69\u6570\u4EE5\
  \u5185\u3067\u306E\u6700\u5927\u7D2F\u7A4D\u91CD\u307F"
---

## 問題

後続駅を表す順列と各駅の得点、正の手数上限 $K$ が与えられる。任意の駅から後続へ一歩以上 $K$ 歩以下進み、到着した駅の得点和を最大化する。

## API

`solve(next, score, k)` に 0 始まり順列、符号付き 32 ビット得点、正の 32 ビット手数を渡す。非空の順列に対する最大得点を符号付き 64 ビットで返す。

## 計算量

時間・空間 $O(N)$。$K$ の値には依存しない。

## なぜ正しいか

各閉路で、長さ上限のある空でない円環部分和の最大値は二周の累積和と単調キューで求まる。閉路和が正でなければ一周を超えて得しない。正なら $K=qL+r$ として、$q$ 周と高々 $r$ 手、または $q-1$ 周と高々 $L$ 手のどちらかで最適になる。全閉路の最大を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicSuccessorWalkPrize.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0}; std::vector<std::int32_t> s{10,-7};
    assert(CyclicSuccessorWalkPrize::solve(p,s,3)==13);
}
~~~
{% endraw %}
