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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointBlockErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEndpointBlockErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualEndpointBlockErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointBlockErasure.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <map>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n// Delete a nonempty interval whose first and last values are\
    \ equal (singletons allowed).\n// The optimal witness consists of disjoint original\
    \ half-open intervals, left to right.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ equal_endpoint_block_erasure(\n        std::span<const int> p,std::span<const\
    \ int> q,std::size_t budget=8'000'000){\n    if(q.size()>p.size())return std::nullopt;\n\
    \    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    const int n=int(p.size()),m=int(q.size()),inf=n+1;\n\
    \    if((p.size()+1)>budget/(q.size()+1))throw std::length_error(\"endpoint DP\
    \ budget\");\n    std::vector<int> previous(n+1,inf),current(n+1,inf);\n    std::vector<int>\
    \ back((p.size()+1)*(q.size()+1),-2);\n    for(int j=0;j<=m;++j){\n        std::map<int,std::pair<int,int>>\
    \ best;current[0]=j?inf:0;\n        for(int i=1;i<=n;++i){\n            auto [it,_]=best.try_emplace(p[i-1],inf,-1);\n\
    \            if(current[i-1]<it->second.first)it->second={current[i-1],i-1};\n\
    \            const auto [val,pos]=it->second;\n            auto& link=back[std::size_t(j)*(p.size()+1)+i];current[i]=inf;\n\
    \            if(val!=inf){current[i]=val+1;link=pos;}\n            if(j && p[i-1]==q[j-1]\
    \ && previous[i-1]<current[i]){\n                current[i]=previous[i-1];link=-1;\n\
    \            }\n        }\n        current.swap(previous);\n    }\n    if(previous[n]==inf)return\
    \ std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>> ans(static_cast<std::size_t>(previous[n]),{0,0});\n\
    \    auto k=ans.size();\n    for(int i=n,j=m;i;){\n        const int a=back[std::size_t(j)*(p.size()+1)+i];\n\
    \        if(a<0){--i;--j;}else{ans[--k]={std::size_t(a),std::size_t(i)};i=a;}\n\
    \    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEndpointBlockErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointBlockErasure.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <map>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n// Delete a nonempty interval whose first and last values are\
    \ equal (singletons allowed).\n// The optimal witness consists of disjoint original\
    \ half-open intervals, left to right.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ equal_endpoint_block_erasure(\n        std::span<const int> p,std::span<const\
    \ int> q,std::size_t budget=8'000'000){\n    if(q.size()>p.size())return std::nullopt;\n\
    \    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    const int n=int(p.size()),m=int(q.size()),inf=n+1;\n\
    \    if((p.size()+1)>budget/(q.size()+1))throw std::length_error(\"endpoint DP\
    \ budget\");\n    std::vector<int> previous(n+1,inf),current(n+1,inf);\n    std::vector<int>\
    \ back((p.size()+1)*(q.size()+1),-2);\n    for(int j=0;j<=m;++j){\n        std::map<int,std::pair<int,int>>\
    \ best;current[0]=j?inf:0;\n        for(int i=1;i<=n;++i){\n            auto [it,_]=best.try_emplace(p[i-1],inf,-1);\n\
    \            if(current[i-1]<it->second.first)it->second={current[i-1],i-1};\n\
    \            const auto [val,pos]=it->second;\n            auto& link=back[std::size_t(j)*(p.size()+1)+i];current[i]=inf;\n\
    \            if(val!=inf){current[i]=val+1;link=pos;}\n            if(j && p[i-1]==q[j-1]\
    \ && previous[i-1]<current[i]){\n                current[i]=previous[i-1];link=-1;\n\
    \            }\n        }\n        current.swap(previous);\n    }\n    if(previous[n]==inf)return\
    \ std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>> ans(static_cast<std::size_t>(previous[n]),{0,0});\n\
    \    auto k=ans.size();\n    for(int i=n,j=m;i;){\n        const int a=back[std::size_t(j)*(p.size()+1)+i];\n\
    \        if(a<0){--i;--j;}else{ans[--k]={std::size_t(a),std::size_t(i)};i=a;}\n\
    \    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualEndpointBlockErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range_06.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualEndpointBlockErasure.hpp
layout: document
title: "\u4E21\u7AEF\u306E\u5024\u304C\u7B49\u3057\u3044\u533A\u9593\u3092\u307E\u3068\
  \u3081\u3066\u524A\u9664\u3059\u308B"
---

両端の値が等しい非空区間を削除する操作で、指定された順序の列 Q を残す。 最少回の削除区間（元添字の半開区間）。

## API

`eez::daily::equal_endpoint_block_erasure(p,q,budget)`

一点だけも削除可。不可能なら `std::nullopt`。N<INT_MAX、既定 800 万表セルを超えれば `std::length_error`。

**計算量：** $O((M+1)N\log(N+2))$ 時間、$O((M+1)(N+1))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualEndpointBlockErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,8,3,5},q{5};
    auto a=equal_endpoint_block_erasure(p,q);
    assert(a && a->size()==1 && a->front().second==3);
}
~~~

## 成立する理由

最終的に残さない点について、各削除操作の両端の元添字を結ぶと、それらの区間は交差せず、入れ子か互いに素になる。内側の先行削除は、両端が等しい外側の削除で最初から丸ごと取り除ける。従って最適解を、残す一点と、両端が等しい互いに交わらない削除区間の分割として探せる。Q の接頭辞を残す P の接頭辞 DP で、終端と同じ値を持つ全始点の前の最小値を辞書に貯める。
