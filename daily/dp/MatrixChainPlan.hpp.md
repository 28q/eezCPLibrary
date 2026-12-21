---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_factorial_coprime_and_chain.cpp
    title: tests/daily_factorial_coprime_and_chain.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/MatrixChainPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MatrixChainPlan.hpp
  bundledCode: "#line 2 \"daily/dp/MatrixChainPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MatrixChainPlan.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct MatrixChainStep { std::size_t begin,split,end; };\nstruct MatrixChainPlan\
    \ {\n    std::uint64_t cost;\n    std::vector<MatrixChainStep> steps;\n};\n\n\
    // Matrix i has shape dimensions[i] x dimensions[i+1].\ninline std::optional<MatrixChainPlan>\
    \ matrix_chain_plan(std::span<const std::uint64_t> dimensions) {\n    using U=std::uint64_t;\n\
    \    using I=std::size_t;\n    constexpr auto max=std::numeric_limits<U>::max();\n\
    \    if(dimensions.empty()) throw std::invalid_argument(\"matrix chain requires\
    \ at least one dimension\");\n    for(auto d:dimensions) if(!d) throw std::invalid_argument(\"\
    matrix dimension must be positive\");\n    const auto n=dimensions.size()-1;\n\
    \    std::vector<std::vector<std::optional<U>>> dp(n+1,std::vector<std::optional<U>>(n+1));\n\
    \    std::vector<std::vector<I>> pick(n+1,std::vector<I>(n+1));\n    for(I i=0;i<=n;++i)\
    \ {\n        dp[i][i]=0;\n        if(i<n) dp[i][i+1]=0;\n    }\n    for(I len=2;len<=n;++len)\
    \ for(I l=0;l<=n-len;++l) {\n        const auto r=l+len;\n        if(dimensions[l]>max/dimensions[r])\
    \ continue;\n        const auto ac=dimensions[l]*dimensions[r];\n        for(auto\
    \ j=l+1;j<r;++j) {\n            if(!dp[l][j] || !dp[j][r] || ac>max/dimensions[j])\
    \ continue;\n            const auto op=ac*dimensions[j],x=*dp[l][j],y=*dp[j][r];\n\
    \            if(x>max-y || x+y>max-op) continue;\n            const auto cand=x+y+op;\n\
    \            if(!dp[l][r] || cand<*dp[l][r]) { dp[l][r]=cand;pick[l][r]=j; }\n\
    \        }\n    }\n    if(!dp[0][n]) return std::nullopt;\n    MatrixChainPlan\
    \ out{*dp[0][n],{}};\n    struct Frame { I l,r;bool done; };\n    std::vector<Frame>\
    \ stack{{0,n,false}};\n    while(!stack.empty()) {\n        const auto [l,r,done]=stack.back();stack.pop_back();\n\
    \        if(r-l<=1) continue;\n        const auto j=pick[l][r];\n        if(done)\
    \ out.steps.push_back({l,j,r});\n        else {\n            stack.push_back({l,r,true});\n\
    \            stack.push_back({j,r,false});\n            stack.push_back({l,j,false});\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MatrixChainPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/MatrixChainPlan.hpp.html\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct MatrixChainStep { std::size_t begin,split,end; };\nstruct MatrixChainPlan\
    \ {\n    std::uint64_t cost;\n    std::vector<MatrixChainStep> steps;\n};\n\n\
    // Matrix i has shape dimensions[i] x dimensions[i+1].\ninline std::optional<MatrixChainPlan>\
    \ matrix_chain_plan(std::span<const std::uint64_t> dimensions) {\n    using U=std::uint64_t;\n\
    \    using I=std::size_t;\n    constexpr auto max=std::numeric_limits<U>::max();\n\
    \    if(dimensions.empty()) throw std::invalid_argument(\"matrix chain requires\
    \ at least one dimension\");\n    for(auto d:dimensions) if(!d) throw std::invalid_argument(\"\
    matrix dimension must be positive\");\n    const auto n=dimensions.size()-1;\n\
    \    std::vector<std::vector<std::optional<U>>> dp(n+1,std::vector<std::optional<U>>(n+1));\n\
    \    std::vector<std::vector<I>> pick(n+1,std::vector<I>(n+1));\n    for(I i=0;i<=n;++i)\
    \ {\n        dp[i][i]=0;\n        if(i<n) dp[i][i+1]=0;\n    }\n    for(I len=2;len<=n;++len)\
    \ for(I l=0;l<=n-len;++l) {\n        const auto r=l+len;\n        if(dimensions[l]>max/dimensions[r])\
    \ continue;\n        const auto ac=dimensions[l]*dimensions[r];\n        for(auto\
    \ j=l+1;j<r;++j) {\n            if(!dp[l][j] || !dp[j][r] || ac>max/dimensions[j])\
    \ continue;\n            const auto op=ac*dimensions[j],x=*dp[l][j],y=*dp[j][r];\n\
    \            if(x>max-y || x+y>max-op) continue;\n            const auto cand=x+y+op;\n\
    \            if(!dp[l][r] || cand<*dp[l][r]) { dp[l][r]=cand;pick[l][r]=j; }\n\
    \        }\n    }\n    if(!dp[0][n]) return std::nullopt;\n    MatrixChainPlan\
    \ out{*dp[0][n],{}};\n    struct Frame { I l,r;bool done; };\n    std::vector<Frame>\
    \ stack{{0,n,false}};\n    while(!stack.empty()) {\n        const auto [l,r,done]=stack.back();stack.pop_back();\n\
    \        if(r-l<=1) continue;\n        const auto j=pick[l][r];\n        if(done)\
    \ out.steps.push_back({l,j,r});\n        else {\n            stack.push_back({l,r,true});\n\
    \            stack.push_back({j,r,false});\n            stack.push_back({l,j,false});\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/MatrixChainPlan.hpp
  requiredBy:
  - tests/daily_factorial_coprime_and_chain.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/MatrixChainPlan.hpp
layout: document
title: "\u884C\u5217\u7A4D\u306E\u6700\u9069\u306A\u62EC\u308A\u65B9"
---

## 問題

積として連なる行列の寸法列が与えられる。スカラー乗算回数が最小になる括り方とその回数を求める。

## API

`matrix_chain_plan(dimensions)`

行列 \(i\) の形は `dimensions[i] × dimensions[i+1]`。寸法は `span<const uint64_t>`。寸法が0または入力が空なら `std::invalid_argument`。寸法列の長さ1なら行列のない積で費用0・手順なし。
`steps` は半開区間 \([l,k)\) と \([k,r)\) の積を表し、0始まりの `{begin,split,end}={l,k,r}` として両方の子の計算が済んだ後に出力される。入力が1行列の場合も手順は空。
最小回数が \(2^{64}-1\) を超えるときだけ `nullopt`。各候補の積と和をあふれ前に検査し、その候補だけを除外する。ちょうど `UINT64_MAX` の最小回数は有効。行列自体は掛けない。

## 計算量

時間 \(O(n^3)\)、領域 \(O(n^2)\)。

## 使用例

~~~cpp
#include "daily/dp/MatrixChainPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint64_t> d{10,100,5,50};
    const auto p=eez::daily::matrix_chain_plan(d).value();
    assert(p.cost==7500 && p.steps.size()==2 && p.steps[0].end==2);
}
~~~
