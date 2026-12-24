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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MexContractionZeroCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexContractionZeroCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/MexContractionZeroCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MexContractionZeroCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Contract any nonempty subarray to its MEX, singletons\
    \ included.\n// Return the minimum moves to exactly m zeroes, with canonical original\
    \ blocks.\nstruct MexZeroBlock{std::size_t left,right;int operations;};\nstruct\
    \ MexZeroAnswer{std::size_t moves;std::vector<MexZeroBlock> blocks;};\ninline\
    \ std::optional<MexZeroAnswer> mex_contraction_zero_count(\n        std::span<const\
    \ int> p,std::size_t m,std::size_t cell_budget=8'000'000){\n    const auto n=p.size();for(int\
    \ x:p)if(x<0)return std::nullopt;\n    if(m>n || (!m && n))return std::nullopt;\n\
    \    if(!n)return MexZeroAnswer{0,{}};\n    if(n>std::size_t(std::numeric_limits<int>::max())/2\
    \ || (m+1)>cell_budget/(n+1))throw std::length_error(\"MEX partition DP budget\"\
    );\n    const int inf=std::numeric_limits<int>::max();std::vector<int> prev(n+1,inf),cur(n+1);\n\
    \    std::vector<std::size_t> pred((m+1)*(n+1));prev[0]=0;\n    for(std::size_t\
    \ j=1;j<=m;++j){\n        std::fill(cur.begin(),cur.end(),inf);\n        std::pair<int,std::size_t>\
    \ before{inf,0},after{inf,0};\n        for(std::size_t i=1;i<=n;++i){\n      \
    \      after=std::min(after,std::pair{prev[i-1],i-1});\n            if(!p[i-1]){before=std::min(before,after);after={inf,0};}\n\
    \            auto set=[&](int old,std::size_t l,int cost){if(old!=inf && old+cost<cur[i]){cur[i]=old+cost;pred[j*(n+1)+i]=l;}};\n\
    \            if(!p[i-1])set(prev[i-1],i-1,0);\n            set(before.first,before.second,2);set(after.first,after.second,1);\n\
    \        }\n        prev.swap(cur);\n    }\n    MexZeroAnswer a{std::size_t(prev[n]),{}};auto\
    \ r=n;\n    for(auto j=m;j>0;--j){\n        auto l=pred[j*(n+1)+r];int k=1;\n\
    \        if(std::find(p.begin()+l,p.begin()+r,0)!=p.begin()+r)k=r==l+1?0:2;\n\
    \        a.blocks.push_back({l,r,k});r=l;\n    }\n    std::reverse(a.blocks.begin(),a.blocks.end());return\
    \ a;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexContractionZeroCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MexContractionZeroCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Contract any nonempty subarray to its MEX, singletons\
    \ included.\n// Return the minimum moves to exactly m zeroes, with canonical original\
    \ blocks.\nstruct MexZeroBlock{std::size_t left,right;int operations;};\nstruct\
    \ MexZeroAnswer{std::size_t moves;std::vector<MexZeroBlock> blocks;};\ninline\
    \ std::optional<MexZeroAnswer> mex_contraction_zero_count(\n        std::span<const\
    \ int> p,std::size_t m,std::size_t cell_budget=8'000'000){\n    const auto n=p.size();for(int\
    \ x:p)if(x<0)return std::nullopt;\n    if(m>n || (!m && n))return std::nullopt;\n\
    \    if(!n)return MexZeroAnswer{0,{}};\n    if(n>std::size_t(std::numeric_limits<int>::max())/2\
    \ || (m+1)>cell_budget/(n+1))throw std::length_error(\"MEX partition DP budget\"\
    );\n    const int inf=std::numeric_limits<int>::max();std::vector<int> prev(n+1,inf),cur(n+1);\n\
    \    std::vector<std::size_t> pred((m+1)*(n+1));prev[0]=0;\n    for(std::size_t\
    \ j=1;j<=m;++j){\n        std::fill(cur.begin(),cur.end(),inf);\n        std::pair<int,std::size_t>\
    \ before{inf,0},after{inf,0};\n        for(std::size_t i=1;i<=n;++i){\n      \
    \      after=std::min(after,std::pair{prev[i-1],i-1});\n            if(!p[i-1]){before=std::min(before,after);after={inf,0};}\n\
    \            auto set=[&](int old,std::size_t l,int cost){if(old!=inf && old+cost<cur[i]){cur[i]=old+cost;pred[j*(n+1)+i]=l;}};\n\
    \            if(!p[i-1])set(prev[i-1],i-1,0);\n            set(before.first,before.second,2);set(after.first,after.second,1);\n\
    \        }\n        prev.swap(cur);\n    }\n    MexZeroAnswer a{std::size_t(prev[n]),{}};auto\
    \ r=n;\n    for(auto j=m;j>0;--j){\n        auto l=pred[j*(n+1)+r];int k=1;\n\
    \        if(std::find(p.begin()+l,p.begin()+r,0)!=p.begin()+r)k=r==l+1?0:2;\n\
    \        a.blocks.push_back({l,r,k});r=l;\n    }\n    std::reverse(a.blocks.begin(),a.blocks.end());return\
    \ a;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MexContractionZeroCount.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MexContractionZeroCount.hpp
layout: document
title: "\u533A\u9593\u3092 MEX \u4E00\u500B\u306B\u7E2E\u3081\u3066\u6307\u5B9A\u500B\
  \u6570\u306E 0 \u3092\u6B8B\u3059"
---

任意の非空区間を一個の MEX に縮約し、最終列をちょうど M 個の 0 にする。 最小手数と、各 0 に対応する元区間・手数。

## API

`eez::daily::mex_contraction_zero_count(p,m,cell_budget)`

一点区間も選べる。MEX は含まれない最小非負整数。0 手の区間は元から 0 一個、1 手なら区間丸ごと、2 手なら丸ごと縮めてからその一個に再び MEX を取る。不正・不能は `std::nullopt`。表の既定予算 8,000,000 セルを超えると `std::length_error`。

**計算量：** $O(NM)$ 時間・空間。空列は定数。

## 使用例

~~~cpp
#include "daily/algorithm/MexContractionZeroCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,2,0,3};
    auto a=mex_contraction_zero_count(p,2);
    assert(a && a->moves==2 && a->blocks.size()==2);
}
~~~

## 成立する理由

各最終 0 の由来は連続区間。最短手数は、単独の 0 は 0、0 を含まない区間は 1、それ以外は 2。0 を含む区間の MEX は正、次にその単独値の MEX が 0 になる。分割 DP の最終区間の左端候補を「最後の 0 より前か後か」で分け、各最小値を走査中に更新して二次の切れ目全探索を避ける。

**関連問題：** [Codeforces 2049A](https://codeforces.com/problemset/problem/2049/A)（元問題は最終個数を選んでよい）
