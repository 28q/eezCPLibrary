---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_08.cpp
    title: tests/sequence_transforms/range_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoncoprimeNeighborMerges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoncoprimeNeighborMerges.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoncoprimeNeighborMerges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoncoprimeNeighborMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct NeighborLcmJoin{std::size_t left,middle,right;std::uint64_t\
    \ result;};\n// Adjacent positive numbers with gcd>1 may be replaced by their\
    \ least common multiple.\ninline std::optional<std::vector<NeighborLcmJoin>> noncoprime_neighbor_merges(\n\
    \        std::span<const std::uint64_t> p,std::span<const std::uint64_t> q,std::size_t\
    \ limit=240){\n    for(auto x:p)if(!x)return std::nullopt;\n    for(auto x:q)if(!x)return\
    \ std::nullopt;\n    if(q.size()>p.size())return std::nullopt;\n    if(p.size()>std::min<std::size_t>(limit,1000))throw\
    \ std::length_error(\"neighbor lcm DP limit\");\n    const auto n=p.size(),m=q.size(),none=n+1;\n\
    \    std::vector<std::vector<std::size_t>> cuts(m+1,std::vector<std::size_t>(n+1,none));cuts[0][0]=0;\n\
    \    struct Block{std::uint64_t value;std::size_t left;};\n    auto append=[](std::vector<Block>&\
    \ st,std::uint64_t v,std::size_t i,std::vector<NeighborLcmJoin>* emit){\n    \
    \    auto l=i;\n        while(!st.empty()){\n            const auto b=st.back();const\
    \ auto g=std::gcd(b.value,v);if(g==1)break;\n            v=(b.value/g)*v;if(emit)emit->push_back({b.left,l,i+1,v});\n\
    \            l=b.left;st.pop_back();\n        }st.push_back({v,l});\n    };\n\
    \    for(std::size_t t=0;t<m;++t)for(std::size_t l=0;l<n;++l)if(cuts[t][l]!=none){\n\
    \        std::vector<Block> st;\n        for(auto i=l;i<n && q[t]%p[i]==0;++i){\n\
    \            append(st,p[i],i,nullptr);\n            if(st.size()==1 && st[0].value==q[t])cuts[t+1][i+1]=l;\n\
    \        }\n    }\n    if(cuts[m][n]==none)return std::nullopt;\n    std::vector<NeighborLcmJoin>\
    \ ans;\n    for(auto t=m,r=n;t;--t){\n        const auto l=cuts[t][r];std::vector<Block>\
    \ st;\n        for(auto i=l;i<r;++i)append(st,p[i],i,&ans);\n        r=l;\n  \
    \  }return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoncoprimeNeighborMerges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoncoprimeNeighborMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct NeighborLcmJoin{std::size_t left,middle,right;std::uint64_t\
    \ result;};\n// Adjacent positive numbers with gcd>1 may be replaced by their\
    \ least common multiple.\ninline std::optional<std::vector<NeighborLcmJoin>> noncoprime_neighbor_merges(\n\
    \        std::span<const std::uint64_t> p,std::span<const std::uint64_t> q,std::size_t\
    \ limit=240){\n    for(auto x:p)if(!x)return std::nullopt;\n    for(auto x:q)if(!x)return\
    \ std::nullopt;\n    if(q.size()>p.size())return std::nullopt;\n    if(p.size()>std::min<std::size_t>(limit,1000))throw\
    \ std::length_error(\"neighbor lcm DP limit\");\n    const auto n=p.size(),m=q.size(),none=n+1;\n\
    \    std::vector<std::vector<std::size_t>> cuts(m+1,std::vector<std::size_t>(n+1,none));cuts[0][0]=0;\n\
    \    struct Block{std::uint64_t value;std::size_t left;};\n    auto append=[](std::vector<Block>&\
    \ st,std::uint64_t v,std::size_t i,std::vector<NeighborLcmJoin>* emit){\n    \
    \    auto l=i;\n        while(!st.empty()){\n            const auto b=st.back();const\
    \ auto g=std::gcd(b.value,v);if(g==1)break;\n            v=(b.value/g)*v;if(emit)emit->push_back({b.left,l,i+1,v});\n\
    \            l=b.left;st.pop_back();\n        }st.push_back({v,l});\n    };\n\
    \    for(std::size_t t=0;t<m;++t)for(std::size_t l=0;l<n;++l)if(cuts[t][l]!=none){\n\
    \        std::vector<Block> st;\n        for(auto i=l;i<n && q[t]%p[i]==0;++i){\n\
    \            append(st,p[i],i,nullptr);\n            if(st.size()==1 && st[0].value==q[t])cuts[t+1][i+1]=l;\n\
    \        }\n    }\n    if(cuts[m][n]==none)return std::nullopt;\n    std::vector<NeighborLcmJoin>\
    \ ans;\n    for(auto t=m,r=n;t;--t){\n        const auto l=cuts[t][r];std::vector<Block>\
    \ st;\n        for(auto i=l;i<r;++i)append(st,p[i],i,&ans);\n        r=l;\n  \
    \  }return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NoncoprimeNeighborMerges.hpp
  requiredBy:
  - tests/sequence_transforms/range_08.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoncoprimeNeighborMerges.hpp
layout: document
title: "\u4E92\u3044\u306B\u7D20\u3067\u306A\u3044\u96A3\u63A5\u4E8C\u6570\u3092\u6700\
  \u5C0F\u516C\u500D\u6570\u306B\u7D50\u5408\u3059\u308B"
---

正整数列 P の隣接二数を、最大公約数が 1 より大きいときに限りその最小公倍数に置き換え、Q を得る。 結合の順序と元区間。

## API

`eez::daily::noncoprime_neighbor_merges(p,q,limit)`

値 0 と不能は std::nullopt。既定 N≤240、最大 1000 を超えれば std::length_error。手数は N−M で固定。

**計算量：** 最大値 $V$ として $O(MN^2\log(V+2))$ 時間、$O(MN+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NoncoprimeNeighborMerges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> p{6,4,3,5},q{12,5};
    auto a=noncoprime_neighbor_merges(p,q);
    assert(a && a->size()==2 && a->back().result==12);
}
~~~

## 成立する理由

ある目標値の元区間に入れるのはその約数だけなので途中の LCM が目標を超えることはない。一区間で可能な結合は順序に依存せず同じ既約列に至る。実際、二つの手が離れれば交換可能、接して (a,b),(b,c) とも結合可なら先にどちらを結合しても残る二数は b の因数を共有し三数の LCM に合流する。各開始位置からスタックで正規化し、一要素になった終点を目標の分割 DP に渡す。
