---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_01.cpp
    title: tests/sequence_transforms/range_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DictionarySetOneCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DictionarySetOneCover.hpp
  bundledCode: "#line 2 \"daily/algorithm/DictionarySetOneCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DictionarySetOneCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct SetOneOffer\
    \ {std::size_t left,right;int price;}; // [left,right)\nstruct SetOneAnswer {std::int64_t\
    \ cost;std::vector<std::size_t> ids;};\n// Each offer sets all bits in its interval\
    \ to one; prices are nonnegative.\ninline std::optional<SetOneAnswer> dictionary_set_one_cover(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const SetOneOffer>\
    \ offers) {\n    const auto n=p.size();\n    if(n!=q.size()) return std::nullopt;\n\
    \    if(n>std::size_t(std::numeric_limits<int>::max())/2) throw std::length_error(\"\
    sequence too long\");\n    std::vector<std::size_t> need(n+1),bad(n+1);\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)||p[i]>q[i])\
    \ return std::nullopt;\n        need[i+1]=need[i]+(p[i]!=q[i]);bad[i+1]=bad[i]+(q[i]==0);\n\
    \    }\n    using E=std::tuple<std::size_t,std::size_t,std::size_t>;\n    std::vector<E>\
    \ valid;\n    for(std::size_t i=0;i<offers.size();++i) {\n        const auto [l,r,c]=offers[i];\n\
    \        if(l>r || r>n || c<0) return std::nullopt;\n        if(bad[l]==bad[r]\
    \ && need[l]<need[r]) valid.emplace_back(need[r],need[l],i);\n    }\n    std::sort(valid.begin(),valid.end());\n\
    \    const auto k=need[n];std::size_t base=1;while(base<k+1) base*=2;\n    constexpr\
    \ auto INF=std::numeric_limits<std::int64_t>::max();\n    using D=std::pair<std::int64_t,std::size_t>;\n\
    \    std::vector<D> tree(2*base,{INF,0});\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ prev(k+1);\n    auto set=[&](std::size_t i,std::int64_t d) {\n        auto v=base+i;tree[v]={d,i};\n\
    \        while(v>1) {v/=2;tree[v]=std::min(tree[2*v],tree[2*v+1]);}\n    };\n\
    \    auto query=[&](std::size_t l,std::size_t r) {\n        D a{INF,0};\n    \
    \    for(l+=base,r+=base;l<r;l/=2,r/=2) {\n            if(l%2) a=std::min(a,tree[l++]);\n\
    \            if(r%2) a=std::min(a,tree[--r]);\n        }\n        return a;\n\
    \    };\n    set(0,0);\n    for(const auto& [r,l,id]:valid) {\n        auto [d,j]=query(l,r);\n\
    \        if(d!=INF && d+offers[id].price<tree[base+r].first) {\n            set(r,d+offers[id].price);prev[r]={j,id};\n\
    \        }\n    }\n    if(tree[base+k].first==INF) return std::nullopt;\n    SetOneAnswer\
    \ ans{tree[base+k].first,{}};\n    for(auto v=k;v;){auto [j,id]=prev[v];ans.ids.push_back(id);v=j;}\n\
    \    std::reverse(ans.ids.begin(),ans.ids.end());return ans;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DictionarySetOneCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DictionarySetOneCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct SetOneOffer\
    \ {std::size_t left,right;int price;}; // [left,right)\nstruct SetOneAnswer {std::int64_t\
    \ cost;std::vector<std::size_t> ids;};\n// Each offer sets all bits in its interval\
    \ to one; prices are nonnegative.\ninline std::optional<SetOneAnswer> dictionary_set_one_cover(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const SetOneOffer>\
    \ offers) {\n    const auto n=p.size();\n    if(n!=q.size()) return std::nullopt;\n\
    \    if(n>std::size_t(std::numeric_limits<int>::max())/2) throw std::length_error(\"\
    sequence too long\");\n    std::vector<std::size_t> need(n+1),bad(n+1);\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)||p[i]>q[i])\
    \ return std::nullopt;\n        need[i+1]=need[i]+(p[i]!=q[i]);bad[i+1]=bad[i]+(q[i]==0);\n\
    \    }\n    using E=std::tuple<std::size_t,std::size_t,std::size_t>;\n    std::vector<E>\
    \ valid;\n    for(std::size_t i=0;i<offers.size();++i) {\n        const auto [l,r,c]=offers[i];\n\
    \        if(l>r || r>n || c<0) return std::nullopt;\n        if(bad[l]==bad[r]\
    \ && need[l]<need[r]) valid.emplace_back(need[r],need[l],i);\n    }\n    std::sort(valid.begin(),valid.end());\n\
    \    const auto k=need[n];std::size_t base=1;while(base<k+1) base*=2;\n    constexpr\
    \ auto INF=std::numeric_limits<std::int64_t>::max();\n    using D=std::pair<std::int64_t,std::size_t>;\n\
    \    std::vector<D> tree(2*base,{INF,0});\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ prev(k+1);\n    auto set=[&](std::size_t i,std::int64_t d) {\n        auto v=base+i;tree[v]={d,i};\n\
    \        while(v>1) {v/=2;tree[v]=std::min(tree[2*v],tree[2*v+1]);}\n    };\n\
    \    auto query=[&](std::size_t l,std::size_t r) {\n        D a{INF,0};\n    \
    \    for(l+=base,r+=base;l<r;l/=2,r/=2) {\n            if(l%2) a=std::min(a,tree[l++]);\n\
    \            if(r%2) a=std::min(a,tree[--r]);\n        }\n        return a;\n\
    \    };\n    set(0,0);\n    for(const auto& [r,l,id]:valid) {\n        auto [d,j]=query(l,r);\n\
    \        if(d!=INF && d+offers[id].price<tree[base+r].first) {\n            set(r,d+offers[id].price);prev[r]={j,id};\n\
    \        }\n    }\n    if(tree[base+k].first==INF) return std::nullopt;\n    SetOneAnswer\
    \ ans{tree[base+k].first,{}};\n    for(auto v=k;v;){auto [j,id]=prev[v];ans.ids.push_back(id);v=j;}\n\
    \    std::reverse(ans.ids.begin(),ans.ids.end());return ans;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DictionarySetOneCover.hpp
  requiredBy:
  - tests/sequence_transforms/range_01.cpp
  timestamp: '2026-12-25 01:47:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DictionarySetOneCover.hpp
layout: document
title: "\u8CBB\u7528\u4ED8\u304D\u6307\u5B9A\u533A\u9593\u306E\u4E00\u62EC\u4EE3\u5165\
  1\u306B\u3088\u308B\u4E8C\u5024\u5217\u5909\u63DB"
---

二値列 $P,Q$ と価格付き区間のリストから、区間内をすべて 1 にする操作を選び、目標へ合わせる最小費用を求める。

## API

`eez::daily::dictionary_set_one_cover(p,q,offers)`

SetOneOffer は (left,right,price)。半開区間・非負 int 費用。空区間や重複も可。長さ違い・不正入力・到達不能は `std::nullopt`。初めから 1 のビットを 0 には戻せない。 $N>\lfloor\mathrm{INT\_MAX}/2\rfloor$ は `std::length_error`。

**計算量：** $O(N+M\log(M+N+2))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DictionarySetOneCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,0}, q{1,1,1};
    std::vector<SetOneOffer> offers{ {0,3,3},{0,1,2},{2,3,2} };
    assert(dictionary_set_one_cover(p,q,offers)->cost==3);
}
~~~

## 成立する理由

目標 0 の位置を含む区間は使用不可。残る各区間を 0→1 が必要な位置の列に射影すると、連番 $[a,b)$ を埋める操作になる。$j$ 番未満を覆った最安値から $a\le j<b$ を満たすものに価格を足して $b$ 番未満まで伸ばす。最適な被覆は右端を厳密に伸ばす順に並べられるので必要十分。右端順の走査と範囲最小木で計算する。
