---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_03.cpp
    title: tests/sequence_transforms/range_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SaturatingAdjacentAbsorption.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SaturatingAdjacentAbsorption.hpp
  bundledCode: "#line 2 \"daily/algorithm/SaturatingAdjacentAbsorption.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SaturatingAdjacentAbsorption.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SaturatingAbsorbStep{std::size_t\
    \ left,split,right;bool left_eats;int result;};\n// Choose adjacent items x,y;\
    \ either may eat the other and becomes max(0,x-y).\n// Witness indices are ORIGINAL\
    \ adjacent spans [left,split), [split,right).\ninline std::optional<std::vector<SaturatingAbsorbStep>>\
    \ saturating_adjacent_absorption(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size(),m=q.size();\n    if(n>64)throw std::length_error(\"\
    saturating absorption supports at most 64 positions\");\n    for(int v:p){if(v<0)return\
    \ std::nullopt;if(v>63)throw std::length_error(\"initial level exceeds 63\");}\n\
    \    for(int v:q)if(v<0 || v>63)return std::nullopt;\n    if(m>n || (!m && n))return\
    \ std::nullopt;\n    using Mask=std::uint64_t;const auto w=n+1;\n    std::vector<Mask>\
    \ dp(w*w);\n    auto cell=[&](std::size_t l,std::size_t r)->Mask&{return dp[l*w+r];};\n\
    \    for(std::size_t i=0;i<n;++i)cell(i,i+1)=Mask(1)<<p[i];\n    for(std::size_t\
    \ len=2;len<=n;++len)for(std::size_t l=0;l+len<=n;++l){\n        const auto r=l+len;Mask\
    \ mask=1; // one orientation always clips to 0\n        for(auto k=l+1;k<r;++k){\n\
    \            const auto a=cell(l,k),b=cell(k,r);\n            for(Mask t=a;t;t&=t-1)mask|=b>>std::countr_zero(t);\n\
    \            for(Mask t=b;t;t&=t-1)mask|=a>>std::countr_zero(t);\n        }\n\
    \        cell(l,r)=mask;\n    }\n    std::vector<std::size_t> from((m+1)*w,w);from[0]=0;\n\
    \    for(std::size_t j=0;j<m;++j)for(std::size_t l=0;l<n;++l)if(from[j*w+l]!=w){\n\
    \        for(auto r=l+1;r<=n;++r)if((cell(l,r)>>q[j])&1)from[(j+1)*w+r]=l;\n \
    \   }\n    if(from[m*w+n]==w)return std::nullopt;\n    std::vector<SaturatingAbsorbStep>\
    \ out;\n    auto build=[&](auto&& self,std::size_t l,std::size_t r,int val)->void{\n\
    \        if(r-l==1)return;\n        for(auto k=l+1;k<r;++k){\n            const\
    \ auto a=cell(l,k),b=cell(k,r);\n            for(Mask x=a;x;x&=x-1)for(Mask y=b;y;y&=y-1){\n\
    \                const int s=std::countr_zero(x),t=std::countr_zero(y);\n    \
    \            const bool left=std::max(0,s-t)==val;\n                if(!left &&\
    \ std::max(0,t-s)!=val)continue;\n                self(self,l,k,s);self(self,k,r,t);out.push_back({l,k,r,left,val});return;\n\
    \            }\n        }\n    };\n    std::size_t r=n;for(std::size_t j=m;j--;){const\
    \ auto l=from[(j+1)*w+r];build(build,l,r,q[j]);r=l;}\n    return out;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SaturatingAdjacentAbsorption.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SaturatingAdjacentAbsorption.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SaturatingAbsorbStep{std::size_t\
    \ left,split,right;bool left_eats;int result;};\n// Choose adjacent items x,y;\
    \ either may eat the other and becomes max(0,x-y).\n// Witness indices are ORIGINAL\
    \ adjacent spans [left,split), [split,right).\ninline std::optional<std::vector<SaturatingAbsorbStep>>\
    \ saturating_adjacent_absorption(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size(),m=q.size();\n    if(n>64)throw std::length_error(\"\
    saturating absorption supports at most 64 positions\");\n    for(int v:p){if(v<0)return\
    \ std::nullopt;if(v>63)throw std::length_error(\"initial level exceeds 63\");}\n\
    \    for(int v:q)if(v<0 || v>63)return std::nullopt;\n    if(m>n || (!m && n))return\
    \ std::nullopt;\n    using Mask=std::uint64_t;const auto w=n+1;\n    std::vector<Mask>\
    \ dp(w*w);\n    auto cell=[&](std::size_t l,std::size_t r)->Mask&{return dp[l*w+r];};\n\
    \    for(std::size_t i=0;i<n;++i)cell(i,i+1)=Mask(1)<<p[i];\n    for(std::size_t\
    \ len=2;len<=n;++len)for(std::size_t l=0;l+len<=n;++l){\n        const auto r=l+len;Mask\
    \ mask=1; // one orientation always clips to 0\n        for(auto k=l+1;k<r;++k){\n\
    \            const auto a=cell(l,k),b=cell(k,r);\n            for(Mask t=a;t;t&=t-1)mask|=b>>std::countr_zero(t);\n\
    \            for(Mask t=b;t;t&=t-1)mask|=a>>std::countr_zero(t);\n        }\n\
    \        cell(l,r)=mask;\n    }\n    std::vector<std::size_t> from((m+1)*w,w);from[0]=0;\n\
    \    for(std::size_t j=0;j<m;++j)for(std::size_t l=0;l<n;++l)if(from[j*w+l]!=w){\n\
    \        for(auto r=l+1;r<=n;++r)if((cell(l,r)>>q[j])&1)from[(j+1)*w+r]=l;\n \
    \   }\n    if(from[m*w+n]==w)return std::nullopt;\n    std::vector<SaturatingAbsorbStep>\
    \ out;\n    auto build=[&](auto&& self,std::size_t l,std::size_t r,int val)->void{\n\
    \        if(r-l==1)return;\n        for(auto k=l+1;k<r;++k){\n            const\
    \ auto a=cell(l,k),b=cell(k,r);\n            for(Mask x=a;x;x&=x-1)for(Mask y=b;y;y&=y-1){\n\
    \                const int s=std::countr_zero(x),t=std::countr_zero(y);\n    \
    \            const bool left=std::max(0,s-t)==val;\n                if(!left &&\
    \ std::max(0,t-s)!=val)continue;\n                self(self,l,k,s);self(self,k,r,t);out.push_back({l,k,r,left,val});return;\n\
    \            }\n        }\n    };\n    std::size_t r=n;for(std::size_t j=m;j--;){const\
    \ auto l=from[(j+1)*w+r];build(build,l,r,q[j]);r=l;}\n    return out;\n}\n}  //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SaturatingAdjacentAbsorption.hpp
  requiredBy:
  - tests/sequence_transforms/range_03.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SaturatingAdjacentAbsorption.hpp
layout: document
title: "\u96A3\u63A5\u3059\u308B (x,y) \u306E max(0,x\u2212y) \u307E\u305F\u306F max(0,y\u2212\
  x) \u3078\u306E\u7E2E\u7D04"
---

隣接する非負整数 x,y を max(0,x−y) または max(0,y−x) の1要素へ縮約する操作を繰り返し、目標列にできるか判定する。 到達判定と元区間に対する吸収手順。

## API

`eez::daily::saturating_adjacent_absorption(p,q)`

左が右を食べると max(0,左−右)、逆なら max(0,右−左)。N≤64、初期値0～63 の小規模専用。上限超過は `std::length_error` で到達不能の `std::nullopt` と区別する。各操作は元の二つの隣接区間をまとめる。

**計算量：** 値の種類の上限を $V=64$、目標長を $M$ とすると $O(N^3V+N^2M+N^2V^2)$ 時間、$O(N^2+NM)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SaturatingAdjacentAbsorption.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,5,1},q{2};
    auto a=saturating_adjacent_absorption(p,q);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

ある区間が一体に縮む最後の操作は、必ず二つの隣り合う区間の結果を併合する。各区間が作れる値を 64 ビットの集合で保存する。左の値が $a$ なら右集合を $a$ ビット右へずらすと右が勝つ差の全候補になり、逆向きも同様。小さい側を食べ手に選べば常に 0 を作れる。最後に指定された列の長さ順に元配列を分割し、区間表を逆にたどって実際の手を復元する。
