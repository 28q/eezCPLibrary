---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_lp_and_euclid.cpp
    title: tests/daily_lp_and_euclid.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/IsotonicL2.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IsotonicL2.hpp
  bundledCode: "#line 2 \"daily/optimization/IsotonicL2.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/IsotonicL2.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct IsotonicL2Block\
    \ { std::size_t begin,end; long double value; };\nstruct IsotonicL2Result {\n\
    \    std::vector<long double> values;\n    std::vector<IsotonicL2Block> blocks;\n\
    };\n\n// Weighted least squares subject to monotonicity.\ninline IsotonicL2Result\
    \ isotonic_l2(std::span<const long double> values,\n    std::span<const long double>\
    \ weights={},bool nondecreasing=true) {\n    if(!weights.empty() && weights.size()!=values.size())\n\
    \        throw std::invalid_argument(\"isotonic weight count mismatch\");\n  \
    \  long double scale=weights.empty()?1:0;\n    for(const auto w:weights) {\n \
    \       if(!(w>0) || !std::isfinite(w)) throw std::invalid_argument(\"isotonic\
    \ weights must be positive and finite\");\n        scale=std::max(scale,w);\n\
    \    }\n    struct Block { std::size_t begin,end;long double average,weight; };\n\
    \    std::vector<Block> stack;\n    for(std::size_t i=0;i<values.size();++i) {\n\
    \        if(!std::isfinite(values[i])) throw std::invalid_argument(\"nonfinite\
    \ isotonic sample\");\n        const auto w=weights.empty()?1:weights[i]/scale;\n\
    \        if(w==0) throw std::underflow_error(\"isotonic weight ratio underflows\"\
    );\n        stack.push_back({i,i+1,values[i],w});\n        while(stack.size()>1)\
    \ {\n            const auto b=stack.back();\n            auto& a=stack[stack.size()-2];\n\
    \            if(nondecreasing?a.average<b.average:a.average>b.average) break;\n\
    \            const auto sum=a.weight+b.weight;\n            a.average=std::lerp(a.average,b.average,b.weight/sum);\n\
    \            a.weight=sum;\n            a.end=b.end;\n            stack.pop_back();\n\
    \        }\n    }\n    IsotonicL2Result result;\n    result.values.resize(values.size());result.blocks.reserve(stack.size());\n\
    \    for(const auto& b:stack) {\n        result.blocks.push_back({b.begin,b.end,b.average});\n\
    \        for(auto j=b.begin;j<b.end;++j) result.values[j]=b.average;\n    }\n\
    \    return result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IsotonicL2.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/IsotonicL2.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct IsotonicL2Block\
    \ { std::size_t begin,end; long double value; };\nstruct IsotonicL2Result {\n\
    \    std::vector<long double> values;\n    std::vector<IsotonicL2Block> blocks;\n\
    };\n\n// Weighted least squares subject to monotonicity.\ninline IsotonicL2Result\
    \ isotonic_l2(std::span<const long double> values,\n    std::span<const long double>\
    \ weights={},bool nondecreasing=true) {\n    if(!weights.empty() && weights.size()!=values.size())\n\
    \        throw std::invalid_argument(\"isotonic weight count mismatch\");\n  \
    \  long double scale=weights.empty()?1:0;\n    for(const auto w:weights) {\n \
    \       if(!(w>0) || !std::isfinite(w)) throw std::invalid_argument(\"isotonic\
    \ weights must be positive and finite\");\n        scale=std::max(scale,w);\n\
    \    }\n    struct Block { std::size_t begin,end;long double average,weight; };\n\
    \    std::vector<Block> stack;\n    for(std::size_t i=0;i<values.size();++i) {\n\
    \        if(!std::isfinite(values[i])) throw std::invalid_argument(\"nonfinite\
    \ isotonic sample\");\n        const auto w=weights.empty()?1:weights[i]/scale;\n\
    \        if(w==0) throw std::underflow_error(\"isotonic weight ratio underflows\"\
    );\n        stack.push_back({i,i+1,values[i],w});\n        while(stack.size()>1)\
    \ {\n            const auto b=stack.back();\n            auto& a=stack[stack.size()-2];\n\
    \            if(nondecreasing?a.average<b.average:a.average>b.average) break;\n\
    \            const auto sum=a.weight+b.weight;\n            a.average=std::lerp(a.average,b.average,b.weight/sum);\n\
    \            a.weight=sum;\n            a.end=b.end;\n            stack.pop_back();\n\
    \        }\n    }\n    IsotonicL2Result result;\n    result.values.resize(values.size());result.blocks.reserve(stack.size());\n\
    \    for(const auto& b:stack) {\n        result.blocks.push_back({b.begin,b.end,b.average});\n\
    \        for(auto j=b.begin;j<b.end;++j) result.values[j]=b.average;\n    }\n\
    \    return result;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/IsotonicL2.hpp
  requiredBy:
  - tests/daily_lp_and_euclid.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/IsotonicL2.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u4E8C\u4E57\u8AA4\u5DEE\u306E\u5358\u8ABF\u56DE\u5E30"
---

## 問題

観測列 \(y_i\) と正の重み \(w_i\) が与えられる。単調な列 \(x_i\) のうち \(\sum_i w_i(x_i-y_i)^2\) を最小にするものを求める。

## API

`isotonic_l2(values[,weights,nondecreasing])`

入力は観測値と重みの `std::span<const long double>`。既定は非減少で、第三引数を偽にすると非増加。空の重み列は全要素の重み1を意味する。空の観測値には空の結果を返す。
`values` は当てはめた列、`blocks` は順に並んだ半開区間 `[begin,end)` と各区間の `value`。同じ平均の隣接ブロックもまとめる。二乗誤差そのものは返さない。
重みを明示した場合の長さ不一致、非有限な観測値、正の有限値でない重みは `std::invalid_argument`。最大重みで割った比が0になると `std::underflow_error`。結果は浮動小数点の近似で、丸め誤差の上界は保証しない。

## 計算量

時間・領域 \(O(N)\)

## 使用例

~~~cpp
#include "daily/optimization/IsotonicL2.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<long double> y{3,1,4},w{1,3,1};
    const auto got=eez::daily::isotonic_l2(y,w);
    assert(std::abs(got.values[0]-1.5L)<1e-12L && got.values[0]==got.values[1]);
}
~~~
