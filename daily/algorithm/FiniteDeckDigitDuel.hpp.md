---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_08.cpp
    title: tests/multiset_expansion_08.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_08_samples.cpp
    title: tests/multiset_expansion_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteDeckDigitDuel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteDeckDigitDuel.hpp
  bundledCode: "#line 2 \"daily/algorithm/FiniteDeckDigitDuel.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteDeckDigitDuel.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<std::uint64_t,std::uint64_t> finite_deck_digit_duel(std::uint32_t\
    \ k,const std::array<std::uint8_t,4>& first,const std::array<std::uint8_t,4>&second){\n\
    \    using U=std::uint64_t;if(k>100000000)throw std::out_of_range(\"copies\");\n\
    \    std::array<std::uint32_t,10> left{};left.fill(k);std::array<U,10>a{},b{};a.fill(1);b.fill(1);\n\
    \    auto take=[&](auto const& hand,auto& powers){for(auto v:hand){if(v<1||v>9||!left[v])throw\
    \ std::invalid_argument(\"invalid digit hand\");--left[v];powers[v]*=10;}};take(first,a);take(second,b);\n\
    \    U n=U(k)*9-8;if(n<2)throw std::invalid_argument(\"two cards required\");U\
    \ x=0,y=0,won=0,total=n*(n-1);\n    for(unsigned d=1;d<=9;++d){x+=a[d]*d;y+=b[d]*d;}\n\
    \    for(unsigned i=1;i<=9;++i)if(left[i])for(unsigned j=1;j<=9;++j)if(left[j]\
    \ && x+9*i*a[i]>y+9*j*b[j])won+=U(left[i])*(left[j]-(i==j));\n    U g=std::gcd(won,total);return\
    \ {won/g,total/g};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteDeckDigitDuel.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteDeckDigitDuel.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<std::uint64_t,std::uint64_t> finite_deck_digit_duel(std::uint32_t\
    \ k,const std::array<std::uint8_t,4>& first,const std::array<std::uint8_t,4>&second){\n\
    \    using U=std::uint64_t;if(k>100000000)throw std::out_of_range(\"copies\");\n\
    \    std::array<std::uint32_t,10> left{};left.fill(k);std::array<U,10>a{},b{};a.fill(1);b.fill(1);\n\
    \    auto take=[&](auto const& hand,auto& powers){for(auto v:hand){if(v<1||v>9||!left[v])throw\
    \ std::invalid_argument(\"invalid digit hand\");--left[v];powers[v]*=10;}};take(first,a);take(second,b);\n\
    \    U n=U(k)*9-8;if(n<2)throw std::invalid_argument(\"two cards required\");U\
    \ x=0,y=0,won=0,total=n*(n-1);\n    for(unsigned d=1;d<=9;++d){x+=a[d]*d;y+=b[d]*d;}\n\
    \    for(unsigned i=1;i<=9;++i)if(left[i])for(unsigned j=1;j<=9;++j)if(left[j]\
    \ && x+9*i*a[i]>y+9*j*b[j])won+=U(left[i])*(left[j]-(i==j));\n    U g=std::gcd(won,total);return\
    \ {won/g,total/g};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FiniteDeckDigitDuel.hpp
  requiredBy:
  - tests/multiset_expansion_08_samples.cpp
  - tests/multiset_expansion_08.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FiniteDeckDigitDuel.hpp
layout: document
title: "\u6709\u9650\u306E\u6570\u5B57\u5C71\u672D\u304B\u3089\u4E00\u679A\u305A\u3064\
  \u914D\u3063\u305F\u6642\u306E\u52DD\u7387\u3092\u6C42\u3081\u308B"
---

数字1から9の札が各 $K$ 枚あり、二人が既に四枚ずつ持つ。残りから一枚ずつ無復元で配り、各手札の値を $\sum_d d\,10^{c_d}$ とする。 先手が厳密に大きな値を得る確率を既約分数で返す。

## API

`finite_deck_digit_duel(k,first,second)` は分子・分母を返す。それぞれ数字1..9の4要素、$K\le10^8$。枚数矛盾・残り2枚未満は例外。

~~~cpp
#include "daily/algorithm/FiniteDeckDigitDuel.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::uint8_t,4> a{1,1,2,2},b{4,4,5,5}; auto p=finite_deck_digit_duel(2,a,b); assert(p.first<=p.second && p.second>0);
}
~~~

## 正当性と計算量

引く数字の順序つき対をすべて試す。第一の数字を引いた後、その数字の残数だけ1減らして第二の選択肢数を掛ける。勝つ対だけ重みを加え、残り枚数 $R$ に対する $R(R-1)$ で割る。

数字種類数と手札枚数は固定。時間・空間 $O(1)$。
