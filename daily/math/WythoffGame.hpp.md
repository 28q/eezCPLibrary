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
    - https://28q.github.io/eezCPLibrary/daily/math/WythoffGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/WythoffGame.hpp
  bundledCode: "#line 2 \"daily/math/WythoffGame.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/WythoffGame.hpp.html\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nnamespace wythoff_detail {\n// A_k=floor(phi*k); for x>=k, x<=A_k iff x*(x-k)<=k*k.\n\
    template<class Z>\nbool at_least(const Z& k,const Z& x) { return x<k || x*(x-k)<=k*k;\
    \ }\n\ntemplate<class Z>\nZ lower_point(const Z& k) {\n    Z l=k,r=k+k;\n    while(l<r)\
    \ {\n        const Z mid=l+(r-l+Z{1})/Z{2};\n        if(at_least(k,mid)) l=mid;\n\
    \        else r=mid-Z{1};\n    }\n    return l;\n}\n\ntemplate<class Z,class Test>\n\
    Z first_true(const Z& limit,Test test) {\n    Z l{0},r=limit;\n    while(l<r)\
    \ {\n        const Z mid=l+(r-l)/Z{2};\n        if(test(mid)) r=mid;\n       \
    \ else l=mid+Z{1};\n    }\n    return l;\n}\n}  // namespace wythoff_detail\n\n\
    // Returns one move to a cold position, preserving the input pile order.\ntemplate<class\
    \ Z>\nstd::optional<std::pair<Z,Z>> wythoff_winning_move(Z a,Z b) {\n    using\
    \ namespace wythoff_detail;\n    if(a<Z{0} || b<Z{0}) throw std::invalid_argument(\"\
    negative Wythoff heap\");\n    const auto swapped=b<a;\n    if(swapped) std::swap(a,b);\n\
    \    const Z d=b-a;\n    Z x=a,y=b;\n    if(at_least(d,a)) {\n        const Z\
    \ next=a+Z{1};\n        if(!at_least(d,next)) return std::nullopt;\n        const\
    \ Z k=first_true(a,[&](const Z& i){return at_least(i,a);});\n        const Z k_next=a+Z{1};\n\
    \        if(!at_least(k,k_next)) y=a+k;\n        else {\n            const Z j=first_true(a,[&](const\
    \ Z& i) {\n                const Z rest=a-i;\n                return at_least(i,rest);\n\
    \            });\n            y=a-j;\n        }\n    } else {\n        x=lower_point(d);\n\
    \        y=x+d;\n    }\n    if(swapped) std::swap(x,y);\n    return std::pair<Z,Z>{x,y};\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/WythoffGame.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/WythoffGame.hpp.html\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nnamespace wythoff_detail {\n// A_k=floor(phi*k); for x>=k, x<=A_k iff x*(x-k)<=k*k.\n\
    template<class Z>\nbool at_least(const Z& k,const Z& x) { return x<k || x*(x-k)<=k*k;\
    \ }\n\ntemplate<class Z>\nZ lower_point(const Z& k) {\n    Z l=k,r=k+k;\n    while(l<r)\
    \ {\n        const Z mid=l+(r-l+Z{1})/Z{2};\n        if(at_least(k,mid)) l=mid;\n\
    \        else r=mid-Z{1};\n    }\n    return l;\n}\n\ntemplate<class Z,class Test>\n\
    Z first_true(const Z& limit,Test test) {\n    Z l{0},r=limit;\n    while(l<r)\
    \ {\n        const Z mid=l+(r-l)/Z{2};\n        if(test(mid)) r=mid;\n       \
    \ else l=mid+Z{1};\n    }\n    return l;\n}\n}  // namespace wythoff_detail\n\n\
    // Returns one move to a cold position, preserving the input pile order.\ntemplate<class\
    \ Z>\nstd::optional<std::pair<Z,Z>> wythoff_winning_move(Z a,Z b) {\n    using\
    \ namespace wythoff_detail;\n    if(a<Z{0} || b<Z{0}) throw std::invalid_argument(\"\
    negative Wythoff heap\");\n    const auto swapped=b<a;\n    if(swapped) std::swap(a,b);\n\
    \    const Z d=b-a;\n    Z x=a,y=b;\n    if(at_least(d,a)) {\n        const Z\
    \ next=a+Z{1};\n        if(!at_least(d,next)) return std::nullopt;\n        const\
    \ Z k=first_true(a,[&](const Z& i){return at_least(i,a);});\n        const Z k_next=a+Z{1};\n\
    \        if(!at_least(k,k_next)) y=a+k;\n        else {\n            const Z j=first_true(a,[&](const\
    \ Z& i) {\n                const Z rest=a-i;\n                return at_least(i,rest);\n\
    \            });\n            y=a-j;\n        }\n    } else {\n        x=lower_point(d);\n\
    \        y=x+d;\n    }\n    if(swapped) std::swap(x,y);\n    return std::pair<Z,Z>{x,y};\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/WythoffGame.hpp
  requiredBy:
  - tests/daily_factorial_coprime_and_chain.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/WythoffGame.hpp
layout: document
title: "Wythoff \u30B2\u30FC\u30E0\u306E\u52DD\u6557\u3068\u5FC5\u52DD\u624B"
---

## 問題

二つの石の山が与えられる。一方の山から任意個、または両方から同じ正の個数を取るゲームで、負け局面か判定し必勝手を求める。

## API

`wythoff_winning_move(a,b)`

最後に手が出せない側が負ける通常ルール。山は非負で、負の値は `std::invalid_argument`。手が出せない $(0,0)$ を含む負け局面では `nullopt`。
勝ち局面なら相手を負け局面に移す操作後の2つの山を、入力と同じ山の順番で返す（昇順への並べ替えはしない）。
型は厳密な符号付き整数。型の幅は呼び出し側で選ぶ。たとえば差を $k$ とする黄金比比較では $k^2$ や $x(x-k)$ を計算するため、山の値だけが収まっても十分ではない。固定幅でのオーバーフローは検査しない。浮動小数点で黄金比を丸めない。

## 計算量

大きい方の山の石数を $U$ とする。$U\ge2$ では $O(\log U)$ 回の整数演算と定数個の整数領域。石が各山に1個以下なら定数回。

## 使用例

~~~cpp
#include "daily/math/WythoffGame.hpp"
#include <cassert>
#include <vector>
int main() {
    assert(!eez::daily::wythoff_winning_move(3LL,5LL));
    const auto move=eez::daily::wythoff_winning_move(6LL,4LL).value();
    assert(move==std::make_pair(5LL,3LL));
}
~~~
