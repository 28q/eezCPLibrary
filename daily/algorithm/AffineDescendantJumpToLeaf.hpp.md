---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_21.cpp
    title: tests/sequence_transport/batch2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_21.cpp
    title: tests/sequence_transport/official2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AffineDescendantJumpToLeaf.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AffineDescendantJumpToLeaf.hpp
  bundledCode: "#line 2 \"daily/algorithm/AffineDescendantJumpToLeaf.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AffineDescendantJumpToLeaf.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/AffineDescendantJumpToLeaf.hpp\"\n#include <optional>\n\
    #line 6 \"daily/algorithm/AffineDescendantJumpToLeaf.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::vector<std::int64_t>,std::vector<int>> affine_descendant_jump_to_leaf(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& a,const std::vector<std::int32_t>&\
    \ b){\n    using namespace transport_detail;Tree t(p);Preorder e(t);check(a.size()==p.size()\
    \ && b.size()==p.size());using I=std::int64_t;\n    U ma=0,mb=0;auto magnitude=[](I\
    \ v){return U(v<0?-v:v);};for(int v=0;v<t.n;++v){ma=std::max(ma,magnitude(a[v]));mb=std::max(mb,magnitude(b[v]));}\n\
    \    if(ma*mb>U(std::numeric_limits<I>::max())/U(t.n))throw std::overflow_error(\"\
    affine fare bound\");\n    auto x=a;std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \    std::size_t base=1;while(base<p.size())base*=2;std::vector<std::size_t> root(2*base);\n\
    \    struct Node{int line;std::size_t left=0,right=0;};std::vector<Node> hull{{-1,0,0}};\n\
    \    std::vector<I> cost(t.n);std::vector<int> next(t.n,-1);\n    auto value=[&](int\
    \ line,std::int32_t at){return std::pair<I,int>{I(b[line])*at+cost[line],line};};\n\
    \    auto put=[&](auto&& self,std::size_t node,std::size_t lo,std::size_t hi,int\
    \ id)->std::size_t{\n        if(node==0){hull.push_back({id,0,0});return hull.size()-1;}auto\
    \ mid=lo+(hi-lo)/2;\n        int cur=hull[node].line;if(value(id,x[mid])<value(cur,x[mid])){std::swap(id,cur);hull[node].line=cur;}\n\
    \        if(hi-lo>1){if(value(id,x[lo])<value(cur,x[lo]))hull[node].left=self(self,hull[node].left,lo,mid,id);\n\
    \            else if(value(id,x[hi-1])<value(cur,x[hi-1]))hull[node].right=self(self,hull[node].right,mid,hi,id);}\n\
    \        return node;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;auto at=std::size_t(std::lower_bound(x.begin(),x.end(),a[v])-x.begin());\n\
    \        std::optional<std::pair<I,int>> best;auto probe=[&](std::size_t node){std::size_t\
    \ lo=0,hi=x.size();\n            while(node){auto val=value(hull[node].line,a[v]);if(!best\
    \ || val<*best)best=val;if(hi-lo==1)break;\n                auto mid=lo+(hi-lo)/2;if(at<mid){hi=mid;node=hull[node].left;}else{lo=mid;node=hull[node].right;}}};\n\
    \        for(std::size_t l=base+e.first[v]+1,r=base+e.past[v];l<r;l/=2,r/=2){if(l%2)probe(root[l++]);if(r%2)probe(root[--r]);}\n\
    \        if(best){cost[v]=best->first;next[v]=best->second;}\n        for(auto\
    \ i=base+e.first[v];i;i/=2)root[i]=put(put,root[i],0,x.size(),v);\n    }\n   \
    \ return {std::move(cost),std::move(next)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AffineDescendantJumpToLeaf.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AffineDescendantJumpToLeaf.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::pair<std::vector<std::int64_t>,std::vector<int>>\
    \ affine_descendant_jump_to_leaf(const std::vector<int>& p,const std::vector<std::int32_t>&\
    \ a,const std::vector<std::int32_t>& b){\n    using namespace transport_detail;Tree\
    \ t(p);Preorder e(t);check(a.size()==p.size() && b.size()==p.size());using I=std::int64_t;\n\
    \    U ma=0,mb=0;auto magnitude=[](I v){return U(v<0?-v:v);};for(int v=0;v<t.n;++v){ma=std::max(ma,magnitude(a[v]));mb=std::max(mb,magnitude(b[v]));}\n\
    \    if(ma*mb>U(std::numeric_limits<I>::max())/U(t.n))throw std::overflow_error(\"\
    affine fare bound\");\n    auto x=a;std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \    std::size_t base=1;while(base<p.size())base*=2;std::vector<std::size_t> root(2*base);\n\
    \    struct Node{int line;std::size_t left=0,right=0;};std::vector<Node> hull{{-1,0,0}};\n\
    \    std::vector<I> cost(t.n);std::vector<int> next(t.n,-1);\n    auto value=[&](int\
    \ line,std::int32_t at){return std::pair<I,int>{I(b[line])*at+cost[line],line};};\n\
    \    auto put=[&](auto&& self,std::size_t node,std::size_t lo,std::size_t hi,int\
    \ id)->std::size_t{\n        if(node==0){hull.push_back({id,0,0});return hull.size()-1;}auto\
    \ mid=lo+(hi-lo)/2;\n        int cur=hull[node].line;if(value(id,x[mid])<value(cur,x[mid])){std::swap(id,cur);hull[node].line=cur;}\n\
    \        if(hi-lo>1){if(value(id,x[lo])<value(cur,x[lo]))hull[node].left=self(self,hull[node].left,lo,mid,id);\n\
    \            else if(value(id,x[hi-1])<value(cur,x[hi-1]))hull[node].right=self(self,hull[node].right,mid,hi,id);}\n\
    \        return node;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;auto at=std::size_t(std::lower_bound(x.begin(),x.end(),a[v])-x.begin());\n\
    \        std::optional<std::pair<I,int>> best;auto probe=[&](std::size_t node){std::size_t\
    \ lo=0,hi=x.size();\n            while(node){auto val=value(hull[node].line,a[v]);if(!best\
    \ || val<*best)best=val;if(hi-lo==1)break;\n                auto mid=lo+(hi-lo)/2;if(at<mid){hi=mid;node=hull[node].left;}else{lo=mid;node=hull[node].right;}}};\n\
    \        for(std::size_t l=base+e.first[v]+1,r=base+e.past[v];l<r;l/=2,r/=2){if(l%2)probe(root[l++]);if(r%2)probe(root[--r]);}\n\
    \        if(best){cost[v]=best->first;next[v]=best->second;}\n        for(auto\
    \ i=base+e.first[v];i;i/=2)root[i]=put(put,root[i],0,x.size(),v);\n    }\n   \
    \ return {std::move(cost),std::move(next)};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AffineDescendantJumpToLeaf.hpp
  requiredBy:
  - tests/sequence_transport/official2_21.cpp
  - tests/sequence_transport/batch2_21.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AffineDescendantJumpToLeaf.hpp
layout: document
title: "\u5B50\u5B6B\u3078\u306E\u79FB\u52D5\u8CBB\u7528\u304C\u4E8C\u9802\u70B9\u4FC2\
  \u6570\u306E\u7A4D\u3068\u306A\u308B\u8449\u3078\u306E\u6700\u5C0F\u8CBB\u7528"
---

## 問題

根付き木で厳密な子孫へ移動できる。出発駅の係数と到着駅の係数の積を運賃とするとき、各駅から葉までの最小総運賃を求める。

## API

`affine_descendant_jump_to_leaf(parent,a,b)`。係数は符号付き 32 bit。$N\max |a_i|\max |b_i| \le 2^{63}-1$ が必要。入力の全実装範囲を超える場合は `overflow_error`。

## 計算量

時間 $O(N\log^2 N)$、空間 $O(N\log N)$。

## なぜ正しいか

下から処理して既に計算した子孫 $u$ を直線 $b_u x+dp_u$ にする。深さ優先順の部分木区間をセグメント木で切り分け、各区間に登録した直線の $x=a_v$ での最小値を Li Chao 木で得る。葉だけは乗継不要で費用 0。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AffineDescendantJumpToLeaf.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto [fare,next]=affine_descendant_jump_to_leaf({-1,0,1},{2,10,-1},{7,-7,5});
    assert(fare[0]==10 && next[0]==2);
}
~~~
{% endraw %}
