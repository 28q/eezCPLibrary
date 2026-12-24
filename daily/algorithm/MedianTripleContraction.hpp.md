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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MedianTripleContraction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MedianTripleContraction.hpp
  bundledCode: "#line 2 \"daily/algorithm/MedianTripleContraction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MedianTripleContraction.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Replace three consecutive values\
    \ by their median. A forest of cuts identifies\n// the three live adjacent subtrees\
    \ by original index boundaries.\nstruct MedianTripleJoin{int left,middle1,middle2,right,value;};\n\
    inline std::optional<std::vector<MedianTripleJoin>> median_triple_contraction(\n\
    \        std::span<const int> p,std::span<const int> q,int n_limit=56){\n    if(q.size()>p.size()\
    \ || (p.size()-q.size())%2 || (q.empty() && !p.empty()))return std::nullopt;\n\
    \    if(n_limit<0 || p.size()>std::size_t(std::min(n_limit,64)))throw std::length_error(\"\
    median triples N limit\");\n    const int n=int(p.size()),m=int(q.size());\n \
    \   using U=std::uint64_t;std::vector<int> values(p.begin(),p.end());\n    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \    auto rank=[&](int x){return int(std::lower_bound(values.begin(),values.end(),x)-values.begin());};\n\
    \    auto low=[](U x){return int(std::countr_zero(x));};\n    auto high=[](U x){return\
    \ 63-int(std::countl_zero(x));};\n    auto mid=[&](U a,U b,U c){\n        // The\
    \ other two children must straddle the candidate in either order.\n        auto\
    \ interval=[](int x,int y){return x>y?U(0):(~U(0)<<x)&(~U(0)>>(63-y));};\n   \
    \     return a&(interval(low(b),high(c))|interval(low(c),high(b)));\n    };\n\
    \    std::vector<std::vector<U>> masks(n+1,std::vector<U>(n+1));\n    for(int\
    \ i=0;i<n;++i)masks[i][i+1]=U(1)<<rank(p[i]);\n    for(int w=3;w<=n;w+=2)for(int\
    \ l=0;l+w<=n;++l){\n        const int r=l+w;\n        for(int i=l+1;i<r-1;i+=2)for(int\
    \ j=i+1;j<r;j+=2){\n            const U a=masks[l][i],b=masks[i][j],c=masks[j][r];\n\
    \            masks[l][r]|=mid(a,b,c)|mid(b,a,c)|mid(c,a,b);\n        }\n    }\n\
    \    std::vector<std::vector<int>> cut(m+1,std::vector<int>(n+1,-1));cut[0][0]=0;\n\
    \    for(int z=0;z<m;++z){\n        const int v=rank(q[z]);\n        if(v==int(values.size())\
    \ || values[v]!=q[z])return std::nullopt;\n        for(int l=0;l<n;++l)if(cut[z][l]>=0){\n\
    \            for(int r=l+1;r<=n;r+=2)if(masks[l][r]&(U(1)<<v))cut[z+1][r]=l;\n\
    \        }\n    }\n    if(cut[m][n]<0)return std::nullopt;\n    std::vector<MedianTripleJoin>\
    \ out;\n    auto emit=[&](auto&& self,int l,int r,int v)->void{\n        if(l+1==r)return;\n\
    \        for(int i=l+1;i<r-1;i+=2)for(int j=i+1;j<r;j+=2){\n            const\
    \ U s[3]{masks[l][i],masks[i][j],masks[j][r]};\n            for(int t=0;t<3;++t)if(s[t]&(U(1)<<v))for(int\
    \ order=1;order<=2;++order){\n                const int a=(t+order)%3,b=3-t-a;int\
    \ chosen[3];\n                if(low(s[a])>v || high(s[b])<v)continue;\n     \
    \           chosen[t]=v;chosen[a]=low(s[a]);chosen[b]=high(s[b]);\n          \
    \      self(self,l,i,chosen[0]);self(self,i,j,chosen[1]);self(self,j,r,chosen[2]);\n\
    \                out.push_back({l,i,j,r,values[v]});return;\n            }\n \
    \       }\n        throw std::logic_error(\"median witness missing\");\n    };\n\
    \    for(int z=m,r=n;z;--z){const int l=cut[z][r];emit(emit,l,r,rank(q[z-1]));r=l;}\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MedianTripleContraction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MedianTripleContraction.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Replace three consecutive values\
    \ by their median. A forest of cuts identifies\n// the three live adjacent subtrees\
    \ by original index boundaries.\nstruct MedianTripleJoin{int left,middle1,middle2,right,value;};\n\
    inline std::optional<std::vector<MedianTripleJoin>> median_triple_contraction(\n\
    \        std::span<const int> p,std::span<const int> q,int n_limit=56){\n    if(q.size()>p.size()\
    \ || (p.size()-q.size())%2 || (q.empty() && !p.empty()))return std::nullopt;\n\
    \    if(n_limit<0 || p.size()>std::size_t(std::min(n_limit,64)))throw std::length_error(\"\
    median triples N limit\");\n    const int n=int(p.size()),m=int(q.size());\n \
    \   using U=std::uint64_t;std::vector<int> values(p.begin(),p.end());\n    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \    auto rank=[&](int x){return int(std::lower_bound(values.begin(),values.end(),x)-values.begin());};\n\
    \    auto low=[](U x){return int(std::countr_zero(x));};\n    auto high=[](U x){return\
    \ 63-int(std::countl_zero(x));};\n    auto mid=[&](U a,U b,U c){\n        // The\
    \ other two children must straddle the candidate in either order.\n        auto\
    \ interval=[](int x,int y){return x>y?U(0):(~U(0)<<x)&(~U(0)>>(63-y));};\n   \
    \     return a&(interval(low(b),high(c))|interval(low(c),high(b)));\n    };\n\
    \    std::vector<std::vector<U>> masks(n+1,std::vector<U>(n+1));\n    for(int\
    \ i=0;i<n;++i)masks[i][i+1]=U(1)<<rank(p[i]);\n    for(int w=3;w<=n;w+=2)for(int\
    \ l=0;l+w<=n;++l){\n        const int r=l+w;\n        for(int i=l+1;i<r-1;i+=2)for(int\
    \ j=i+1;j<r;j+=2){\n            const U a=masks[l][i],b=masks[i][j],c=masks[j][r];\n\
    \            masks[l][r]|=mid(a,b,c)|mid(b,a,c)|mid(c,a,b);\n        }\n    }\n\
    \    std::vector<std::vector<int>> cut(m+1,std::vector<int>(n+1,-1));cut[0][0]=0;\n\
    \    for(int z=0;z<m;++z){\n        const int v=rank(q[z]);\n        if(v==int(values.size())\
    \ || values[v]!=q[z])return std::nullopt;\n        for(int l=0;l<n;++l)if(cut[z][l]>=0){\n\
    \            for(int r=l+1;r<=n;r+=2)if(masks[l][r]&(U(1)<<v))cut[z+1][r]=l;\n\
    \        }\n    }\n    if(cut[m][n]<0)return std::nullopt;\n    std::vector<MedianTripleJoin>\
    \ out;\n    auto emit=[&](auto&& self,int l,int r,int v)->void{\n        if(l+1==r)return;\n\
    \        for(int i=l+1;i<r-1;i+=2)for(int j=i+1;j<r;j+=2){\n            const\
    \ U s[3]{masks[l][i],masks[i][j],masks[j][r]};\n            for(int t=0;t<3;++t)if(s[t]&(U(1)<<v))for(int\
    \ order=1;order<=2;++order){\n                const int a=(t+order)%3,b=3-t-a;int\
    \ chosen[3];\n                if(low(s[a])>v || high(s[b])<v)continue;\n     \
    \           chosen[t]=v;chosen[a]=low(s[a]);chosen[b]=high(s[b]);\n          \
    \      self(self,l,i,chosen[0]);self(self,i,j,chosen[1]);self(self,j,r,chosen[2]);\n\
    \                out.push_back({l,i,j,r,values[v]});return;\n            }\n \
    \       }\n        throw std::logic_error(\"median witness missing\");\n    };\n\
    \    for(int z=m,r=n;z;--z){const int l=cut[z][r];emit(emit,l,r,rank(q[z-1]));r=l;}\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MedianTripleContraction.hpp
  requiredBy:
  - tests/sequence_transforms/range_06.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MedianTripleContraction.hpp
layout: document
title: "\u96A3\u308A\u5408\u3046\u4E09\u70B9\u3092\u4E2D\u592E\u5024\u4E00\u500B\u306B\
  \u7E2E\u7D04\u3059\u308B"
---

連続する三要素を中央値一個に置換し、列 P を指定列 Q にできるか判定する。 可能なら各三分割とその中央値を、実行順に返す。

## API

`eez::daily::median_triple_contraction(p,q,n_limit)`

既定 N≤56、最大 64。予算超過は `std::length_error`、不能は `std::nullopt`。各 join の [left,middle1),[middle1,middle2),[middle2,right) は既に一要素に縮約済みの元区間。成功時は $(N-M)/2$ 手。

**計算量：** $O(N^4+MN^2)$ 時間、$O(N^2+MN)$ 空間（最大 64 相異値）。

## 使用例

~~~cpp
#include "daily/algorithm/MedianTripleContraction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,0,2,5},q{2,5};
    auto a=median_triple_contraction(p,q);
    assert(a && a->size()==1 && a->front().value==2);
}
~~~

## 成立する理由

各生き残りは奇数長の連続区間からできる。全ての奇数長区間の可能な最終値を、P に現れる値の 64 ビット集合で記録。最後の三分割で中央値 v を得るには、一つの子が v を持ち、残る二つから v 以下と v 以上を選べれば必要十分。各集合の最小・最大順位だけでこの条件を集約する。最後に目標の各値に対応する区間分割を DP で選び、成功した三分割を後順に出力する。
