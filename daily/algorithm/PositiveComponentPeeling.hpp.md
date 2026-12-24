---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_06.cpp
    title: tests/sequence_transforms/range_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PositiveComponentPeeling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PositiveComponentPeeling.hpp
  bundledCode: "#line 2 \"daily/algorithm/PositiveComponentPeeling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PositiveComponentPeeling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PositivePeel{std::size_t left,right;int amount;};\n// On a maximal\
    \ positive component, subtract its current minimum everywhere.\ninline std::optional<std::vector<PositivePeel>>\
    \ positive_component_peeling(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    if(p.size()!=q.size())return std::nullopt;\n    const auto n=p.size();std::vector<PositivePeel>\
    \ ans;if(!n)return ans;\n    std::vector<std::size_t> lc(n,n),rc(n,n),st;std::vector<int>\
    \ d(n);\n    for(std::size_t i=0;i<n;++i){\n        if(q[i]<0 || p[i]<q[i])return\
    \ std::nullopt;\n        d[i]=p[i]-q[i];auto last=n;\n        while(!st.empty()\
    \ && p[st.back()]>p[i]){last=st.back();st.pop_back();}\n        if(!st.empty())rc[st.back()]=i;\n\
    \        lc[i]=last;st.push_back(i);\n    }\n    const auto root=st.front();std::vector<std::size_t>\
    \ order{root},lo(n),hi(n);\n    std::vector<int> mn=d,mx=d;\n    for(std::size_t\
    \ k=0;k<order.size();++k){\n        const auto x=order[k];\n        if(lc[x]!=n)order.push_back(lc[x]);\n\
    \        if(rc[x]!=n)order.push_back(rc[x]);\n    }\n    for(auto it=order.rbegin();it!=order.rend();++it){\n\
    \        const auto x=*it;lo[x]=x;hi[x]=x+1;\n        for(auto y:{lc[x],rc[x]})if(y!=n){\n\
    \            lo[x]=std::min(lo[x],lo[y]);hi[x]=std::max(hi[x],hi[y]);\n      \
    \      mn[x]=std::min(mn[x],mn[y]);mx[x]=std::max(mx[x],mx[y]);\n        }\n \
    \   }\n    std::vector<std::pair<std::size_t,int>> todo{ {root,0} };\n    while(!todo.empty()){\n\
    \        const auto [x,base]=todo.back();todo.pop_back();\n        if(mn[x]==base\
    \ && mx[x]==base)continue;\n        if(q[x]!=0)return std::nullopt;\n        if(p[x]>base)ans.push_back({lo[x],hi[x],p[x]-base});\n\
    \        for(auto y:{rc[x],lc[x]})if(y!=n)todo.emplace_back(y,p[x]);\n    }\n\
    \    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PositiveComponentPeeling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PositiveComponentPeeling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PositivePeel{std::size_t left,right;int amount;};\n// On a maximal\
    \ positive component, subtract its current minimum everywhere.\ninline std::optional<std::vector<PositivePeel>>\
    \ positive_component_peeling(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    if(p.size()!=q.size())return std::nullopt;\n    const auto n=p.size();std::vector<PositivePeel>\
    \ ans;if(!n)return ans;\n    std::vector<std::size_t> lc(n,n),rc(n,n),st;std::vector<int>\
    \ d(n);\n    for(std::size_t i=0;i<n;++i){\n        if(q[i]<0 || p[i]<q[i])return\
    \ std::nullopt;\n        d[i]=p[i]-q[i];auto last=n;\n        while(!st.empty()\
    \ && p[st.back()]>p[i]){last=st.back();st.pop_back();}\n        if(!st.empty())rc[st.back()]=i;\n\
    \        lc[i]=last;st.push_back(i);\n    }\n    const auto root=st.front();std::vector<std::size_t>\
    \ order{root},lo(n),hi(n);\n    std::vector<int> mn=d,mx=d;\n    for(std::size_t\
    \ k=0;k<order.size();++k){\n        const auto x=order[k];\n        if(lc[x]!=n)order.push_back(lc[x]);\n\
    \        if(rc[x]!=n)order.push_back(rc[x]);\n    }\n    for(auto it=order.rbegin();it!=order.rend();++it){\n\
    \        const auto x=*it;lo[x]=x;hi[x]=x+1;\n        for(auto y:{lc[x],rc[x]})if(y!=n){\n\
    \            lo[x]=std::min(lo[x],lo[y]);hi[x]=std::max(hi[x],hi[y]);\n      \
    \      mn[x]=std::min(mn[x],mn[y]);mx[x]=std::max(mx[x],mx[y]);\n        }\n \
    \   }\n    std::vector<std::pair<std::size_t,int>> todo{ {root,0} };\n    while(!todo.empty()){\n\
    \        const auto [x,base]=todo.back();todo.pop_back();\n        if(mn[x]==base\
    \ && mx[x]==base)continue;\n        if(q[x]!=0)return std::nullopt;\n        if(p[x]>base)ans.push_back({lo[x],hi[x],p[x]-base});\n\
    \        for(auto y:{rc[x],lc[x]})if(y!=n)todo.emplace_back(y,p[x]);\n    }\n\
    \    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PositiveComponentPeeling.hpp
  requiredBy:
  - tests/sequence_transforms/range_06.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PositiveComponentPeeling.hpp
layout: document
title: "\u6B63\u306E\u9023\u7D50\u533A\u9593\u5168\u4F53\u304B\u3089\u305D\u306E\u6700\
  \u5C0F\u5024\u3092\u5F15\u304F"
---

非負列 P の正値の極大連続区間を一つ選び、区間内最小値を一斉に引いて Q にする。 必要な区間・各回の減算量と回数。

## API

`eez::daily::positive_component_peeling(p,q)`

元添字による [left,right)。不正・到達不能なら `std::nullopt`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PositiveComponentPeeling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,4},q{0,0,3};
    auto a=positive_component_peeling(p,q);
    assert(a && a->size()==2 && a->front().amount==1);
}
~~~

## 成立する理由

操作後に最小値の場所が 0 になり、残りは左右に分裂する。異なる成分だけが独立に動ける。最小 Cartesian tree を作り、祖先によって既に引かれた量を持って反復走査する。区間全体の必要減算量が既減算量と等しければそこで停止。違うなら最小位置を目標 0 にできなければならず、正なら全体を一度だけ引く。最小がすでに 0 の節点は操作せず左右を分けるので、初期 0 や同率最小も扱える。
