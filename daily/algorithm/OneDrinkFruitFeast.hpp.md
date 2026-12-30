---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_05_samples.cpp
    title: tests/multiset_expansion_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneDrinkFruitFeast.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneDrinkFruitFeast.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneDrinkFruitFeast.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneDrinkFruitFeast.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t one_drink_feast(std::uint32_t\
    \ cap,std::uint32_t a,std::uint32_t b){\n    if(!a||!b)throw std::invalid_argument(\"\
    positive fruit needed\");\n    if(std::uint64_t(cap)+1>std::vector<bool>().max_size())throw\
    \ std::length_error(\"fullness table\");\n    std::vector<bool> before(std::size_t(cap)+1),after(before);before[0]=true;\n\
    \    auto closure=[&](std::vector<bool>& state){for(std::uint64_t x=0;x<=cap;++x)if(state[x]){if(a<=cap-x)state[x+a]=true;if(b<=cap-x)state[x+b]=true;}};\n\
    \    closure(before);for(std::uint64_t x=0;x<=cap;++x)if(before[x])after[x/2]=true;\n\
    \    closure(after);for(std::uint32_t x=cap;;--x)if(before[x]||after[x])return\
    \ x;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneDrinkFruitFeast.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneDrinkFruitFeast.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t one_drink_feast(std::uint32_t\
    \ cap,std::uint32_t a,std::uint32_t b){\n    if(!a||!b)throw std::invalid_argument(\"\
    positive fruit needed\");\n    if(std::uint64_t(cap)+1>std::vector<bool>().max_size())throw\
    \ std::length_error(\"fullness table\");\n    std::vector<bool> before(std::size_t(cap)+1),after(before);before[0]=true;\n\
    \    auto closure=[&](std::vector<bool>& state){for(std::uint64_t x=0;x<=cap;++x)if(state[x]){if(a<=cap-x)state[x+a]=true;if(b<=cap-x)state[x+b]=true;}};\n\
    \    closure(before);for(std::uint64_t x=0;x<=cap;++x)if(before[x])after[x/2]=true;\n\
    \    closure(after);for(std::uint32_t x=cap;;--x)if(before[x]||after[x])return\
    \ x;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneDrinkFruitFeast.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  - tests/multiset_expansion_05_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneDrinkFruitFeast.hpp
layout: document
title: "A\u30FBB \u306E\u52A0\u7B97\u3068\u4E00\u5EA6\u306E\u5E8A\u534A\u6E1B\u3067\
  \u4E0A\u9650\u4EE5\u4E0B\u306E\u6700\u5927\u5024\u3092\u6C42\u3081\u308B"
---

初期値は 0。上限 $T$ を超えない範囲で $A$ または $B$ を任意回加えられる。途中で一度だけ現在値を切り捨て半分にできる。 到達できる最大値を求める。

## API

`one_drink_feast(cap,a,b)` は最大値。果物の増分は正。メモリは上限に比例するため公式規模 $T\le5\cdot 10^6$ 等に適する。

~~~cpp
#include "daily/algorithm/OneDrinkFruitFeast.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(one_drink_feast(8,5,6)==8);
}
~~~

## 正当性と計算量

水の前後の 2 層を作る。果物を食べる遷移は正方向だけなので、第一層は満腹度昇順で全到達状態を計算できる。第一層の $x$ から第二層の $\lfloor x/2\rfloor$ に移した後、もう一度同じ正方向の閉包を取る。水なしの解も比較する。

時間・空間とも $O(T+1)$。
