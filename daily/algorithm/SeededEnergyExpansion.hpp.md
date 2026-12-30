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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeededEnergyExpansion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeededEnergyExpansion.hpp
  bundledCode: "#line 2 \"daily/algorithm/SeededEnergyExpansion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SeededEnergyExpansion.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// The seed is occupied initially and has no energy effect. Absorbing a neighbor\n\
    // applies its signed energy, and the new balance must never become negative.\n\
    inline std::optional<std::vector<std::size_t>> seeded_energy_expansion(\n    \
    \    std::span<const int> p,std::size_t seed,std::size_t left,std::size_t right,\n\
    \        int initial,std::size_t cell_budget=8'000'000){\n    if(initial<0 ||\
    \ left>seed || seed>=right || right>p.size())return std::nullopt;\n    if(right-left>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"interval too long\");\n    const auto a=seed-left,b=right-1-seed;\n\
    \    if((a+1)>cell_budget/(b+1))throw std::length_error(\"energy DP budget\");\n\
    \    std::vector<std::int64_t> x(a+1),y(b+1);\n    for(std::size_t i=1;i<=a;++i)x[i]=x[i-1]+p[seed-i];\n\
    \    for(std::size_t j=1;j<=b;++j)y[j]=y[j-1]+p[seed+j];\n    std::vector<unsigned\
    \ char> pred((a+1)*(b+1));pred[0]=3;\n    for(std::size_t i=0;i<=a;++i)for(std::size_t\
    \ j=0;j<=b;++j){\n        const auto k=i*(b+1)+j;\n        if(k==0 || std::int64_t(initial)+x[i]+y[j]<0)continue;\n\
    \        if(i && pred[k-(b+1)])pred[k]=1;\n        else if(j && pred[k-1])pred[k]=2;\n\
    \    }\n    if(!pred.back())return std::nullopt;\n    std::vector<std::size_t>\
    \ ans(a+b);\n    for(std::size_t i=a,j=b;i+j;){\n        if(pred[i*(b+1)+j]==1){ans[i+j-1]=seed-i;--i;}\n\
    \        else{ans[i+j-1]=seed+j;--j;}\n    }\n    return ans;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeededEnergyExpansion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeededEnergyExpansion.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// The seed is occupied initially and has no energy effect. Absorbing a neighbor\n\
    // applies its signed energy, and the new balance must never become negative.\n\
    inline std::optional<std::vector<std::size_t>> seeded_energy_expansion(\n    \
    \    std::span<const int> p,std::size_t seed,std::size_t left,std::size_t right,\n\
    \        int initial,std::size_t cell_budget=8'000'000){\n    if(initial<0 ||\
    \ left>seed || seed>=right || right>p.size())return std::nullopt;\n    if(right-left>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"interval too long\");\n    const auto a=seed-left,b=right-1-seed;\n\
    \    if((a+1)>cell_budget/(b+1))throw std::length_error(\"energy DP budget\");\n\
    \    std::vector<std::int64_t> x(a+1),y(b+1);\n    for(std::size_t i=1;i<=a;++i)x[i]=x[i-1]+p[seed-i];\n\
    \    for(std::size_t j=1;j<=b;++j)y[j]=y[j-1]+p[seed+j];\n    std::vector<unsigned\
    \ char> pred((a+1)*(b+1));pred[0]=3;\n    for(std::size_t i=0;i<=a;++i)for(std::size_t\
    \ j=0;j<=b;++j){\n        const auto k=i*(b+1)+j;\n        if(k==0 || std::int64_t(initial)+x[i]+y[j]<0)continue;\n\
    \        if(i && pred[k-(b+1)])pred[k]=1;\n        else if(j && pred[k-1])pred[k]=2;\n\
    \    }\n    if(!pred.back())return std::nullopt;\n    std::vector<std::size_t>\
    \ ans(a+b);\n    for(std::size_t i=a,j=b;i+j;){\n        if(pred[i*(b+1)+j]==1){ans[i+j-1]=seed-i;--i;}\n\
    \        else{ans[i+j-1]=seed+j;--j;}\n    }\n    return ans;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SeededEnergyExpansion.hpp
  requiredBy:
  - tests/sequence_transforms/range_06.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeededEnergyExpansion.hpp
layout: document
title: "\u9078\u629E\u533A\u9593\u3092\u96A3\u63A5\u8981\u7D20\u3067\u62E1\u5F35\u3057\
  \u3066\u9014\u4E2D\u306E\u7D2F\u7A4D\u91CF\u3092\u975E\u8CA0\u306B\u3059\u308B\u53EF\
  \u5426"
---

開始点と符号付き整数列が与えられる。現在の選択区間に隣接する要素を1つずつ加え、累積量を非負に保って指定区間全体を選択する。 吸収する元添字の列。

## API

`eez::daily::seeded_energy_expansion(p,seed,left,right,initial,cell_budget)`

目標は [left,right)、端までしか吸収しない。種点は初めから含まれ、その値は残量に加えない。各吸収後の残量は非負。不能・不正は `std::nullopt`。既定 800 万セル、長さ INT_MAX 以下。予算超過は `std::length_error`。

**計算量：** 左・右の個数 $L,R$ として $O((L+1)(R+1))$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/SeededEnergyExpansion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-3,0,4,-1};
    auto a=seeded_energy_expansion(p,1,0,4,0);
    assert(a && a->front()==2 && a->size()==3);
}
~~~

## 成立する理由

左右から何個ずつ取ったかで領域とエネルギー残量は一意。左右それぞれの累積和からその残量を計算し、直前のどちらか一方の状態から到達できる非負状態だけを残す。最後に前駆方向を逆に読む。
