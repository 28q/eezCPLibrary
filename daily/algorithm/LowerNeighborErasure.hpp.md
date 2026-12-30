---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_05.cpp
    title: tests/sequence_transforms/range_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LowerNeighborErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowerNeighborErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/LowerNeighborErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LowerNeighborErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PredecessorErase{std::size_t index,donor;};\n\
    // Erase one position x only while it is adjacent to a survivor with value x-1.\n\
    inline std::optional<std::vector<PredecessorErase>> lower_neighbor_erasure(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t limit=350){\n\
    \    const auto n=p.size(),m=q.size();if(m>n)return std::nullopt;\n    if(n>limit\
    \ || n>2000)throw std::length_error(\"neighbor deletion DP budget\");\n    const\
    \ auto w=n+2,nil=w;std::vector<std::size_t> cut(w*w,nil);\n    auto can=[&](std::size_t\
    \ l,std::size_t r){return r==l+1 || cut[l*w+r]!=nil;};\n    auto donor=[&](std::size_t\
    \ a,std::size_t k){return a>0 && a<=n && std::int64_t(p[a-1])+1==p[k-1];};\n \
    \   for(std::size_t len=2;len<w;++len)for(std::size_t l=0;l+len<w;++l){\n    \
    \    const auto r=l+len;for(auto k=l+1;k<r;++k)if((donor(l,k)||donor(r,k)) &&\
    \ can(l,k) && can(k,r)){\n            cut[l*w+r]=k;break;\n        }\n    }\n\
    \    std::vector<std::size_t> prev((m+1)*w,nil);prev[0]=0;\n    for(std::size_t\
    \ j=0;j<m;++j)for(std::size_t l=0;l<=n;++l)if(prev[j*w+l]!=nil){\n        for(auto\
    \ r=l+1;r<=n;++r)if(q[j]==p[r-1] && can(l,r))prev[(j+1)*w+r]=l;\n    }\n    std::size_t\
    \ last=nil;for(std::size_t l=0;l<=n;++l)if(prev[m*w+l]!=nil && can(l,n+1)){last=l;break;}\n\
    \    if(last==nil)return std::nullopt;\n    std::vector<std::size_t> kept{n+1,last};\n\
    \    for(std::size_t j=m;j>0;--j){last=prev[j*w+last];kept.push_back(last);}\n\
    \    std::reverse(kept.begin(),kept.end());std::vector<PredecessorErase> ans;\n\
    \    auto build=[&](auto&& self,std::size_t l,std::size_t r)->void{\n        if(r-l<=1)return;\n\
    \        const auto k=cut[l*w+r];self(self,l,k);self(self,k,r);\n        ans.push_back({k-1,(donor(l,k)?l:r)-1});\n\
    \    };\n    for(std::size_t i=1;i<kept.size();++i)build(build,kept[i-1],kept[i]);\n\
    \    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowerNeighborErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LowerNeighborErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PredecessorErase{std::size_t index,donor;};\n\
    // Erase one position x only while it is adjacent to a survivor with value x-1.\n\
    inline std::optional<std::vector<PredecessorErase>> lower_neighbor_erasure(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t limit=350){\n\
    \    const auto n=p.size(),m=q.size();if(m>n)return std::nullopt;\n    if(n>limit\
    \ || n>2000)throw std::length_error(\"neighbor deletion DP budget\");\n    const\
    \ auto w=n+2,nil=w;std::vector<std::size_t> cut(w*w,nil);\n    auto can=[&](std::size_t\
    \ l,std::size_t r){return r==l+1 || cut[l*w+r]!=nil;};\n    auto donor=[&](std::size_t\
    \ a,std::size_t k){return a>0 && a<=n && std::int64_t(p[a-1])+1==p[k-1];};\n \
    \   for(std::size_t len=2;len<w;++len)for(std::size_t l=0;l+len<w;++l){\n    \
    \    const auto r=l+len;for(auto k=l+1;k<r;++k)if((donor(l,k)||donor(r,k)) &&\
    \ can(l,k) && can(k,r)){\n            cut[l*w+r]=k;break;\n        }\n    }\n\
    \    std::vector<std::size_t> prev((m+1)*w,nil);prev[0]=0;\n    for(std::size_t\
    \ j=0;j<m;++j)for(std::size_t l=0;l<=n;++l)if(prev[j*w+l]!=nil){\n        for(auto\
    \ r=l+1;r<=n;++r)if(q[j]==p[r-1] && can(l,r))prev[(j+1)*w+r]=l;\n    }\n    std::size_t\
    \ last=nil;for(std::size_t l=0;l<=n;++l)if(prev[m*w+l]!=nil && can(l,n+1)){last=l;break;}\n\
    \    if(last==nil)return std::nullopt;\n    std::vector<std::size_t> kept{n+1,last};\n\
    \    for(std::size_t j=m;j>0;--j){last=prev[j*w+last];kept.push_back(last);}\n\
    \    std::reverse(kept.begin(),kept.end());std::vector<PredecessorErase> ans;\n\
    \    auto build=[&](auto&& self,std::size_t l,std::size_t r)->void{\n        if(r-l<=1)return;\n\
    \        const auto k=cut[l*w+r];self(self,l,k);self(self,k,r);\n        ans.push_back({k-1,(donor(l,k)?l:r)-1});\n\
    \    };\n    for(std::size_t i=1;i<kept.size();++i)build(build,kept[i-1],kept[i]);\n\
    \    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LowerNeighborErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LowerNeighborErasure.hpp
layout: document
title: "\u5024 x\u22121 \u304C\u96A3\u63A5\u3057\u3066\u3044\u308B\u8981\u7D20 x \u306E\
  \u524A\u9664\u306B\u3088\u308B\u5217\u5909\u63DB"
---

現在隣接している値のどちらかが x−1 のときに限り x の位置を削除できる。目標列を残せるか判定する。 各削除位置と実行時に隣接している donor の元添字。

## API

`eez::daily::lower_neighbor_erasure(p,q,limit)`

何もない列外には donor がいない。左右どちらでも可。既定 N≤350、絶対上限 2000。予算超過は `std::length_error`、到達不能は `std::nullopt`。

**計算量：** $O(N^3+MN^2)$ 時間、$O(N^2+MN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LowerNeighborErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,2},q{0};
    auto a=lower_neighbor_erasure(p,q);
    assert(a && a->front().index==2 && a->front().donor==1);
}
~~~

## 成立する理由

残す二点に挟まれた開区間は他の隙間と独立。隙間から最後に消す点 k には左端か右端が一つ小さい必要があり、k を残したまま左右の開区間を先に消せれば十分。この区間 DP と Q の各要素をどの添字として残すかの部分列 DP を組み合わせる。配列端には donor にならない番兵を置き、元添字の手順を後順で出す。
