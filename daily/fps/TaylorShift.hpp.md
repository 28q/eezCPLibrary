---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_ring_and_combinatorics.cpp
    title: tests/daily_ring_and_combinatorics.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-daily-polynomial-taylor-shift.test.cpp
    title: verify/verify-yosupo-fps/yosupo-daily-polynomial-taylor-shift.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/TaylorShift.hpp\"\n#include <cstddef>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    // ascending coefficients of f(x+shift); convolution must return a full product\n\
    // (it may omit trailing zeros). inv is called once, at (n-1)!.\ntemplate<class\
    \ T, class Convolution, class Inverse>\nstd::vector<T> taylor_shift(std::span<const\
    \ T> f, const T& shift, const T& zero,\n                           const T& one,\
    \ Convolution conv, Inverse inv) {\n    const std::size_t n = f.size();\n    if\
    \ (n <= 1) return std::vector<T>(f.begin(), f.end());\n    std::vector<T> fact(n,\
    \ one), ifact(n, one), a(n, zero), b(n, zero);\n    T integer = one;\n    for\
    \ (std::size_t i=1; i<n; ++i) {\n        fact[i] = fact[i-1]*integer;\n      \
    \  integer = integer + one;\n    }\n    if (fact.back() == zero) throw std::invalid_argument(\"\
    Taylor shift requires invertible factorial\");\n    ifact.back() = inv(fact.back());\n\
    \    integer = integer - one;\n    for (std::size_t i=n-1; i>0; --i) {\n     \
    \   ifact[i-1] = ifact[i]*integer;\n        integer = integer - one;\n    }\n\
    \    T power = one;\n    for (std::size_t i=0; i<n; ++i) {\n        a[n-1-i] =\
    \ f[i]*fact[i];\n        b[i] = power*ifact[i];\n        power = power*shift;\n\
    \    }\n    auto ab = conv(a, b);\n    for (std::size_t i=0; i<n; ++i)\n     \
    \   a[i] = n-1-i < ab.size() ? ab[n-1-i]*ifact[i] : zero;\n    return a;\n}\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// ascending coefficients of f(x+shift);\
    \ convolution must return a full product\n// (it may omit trailing zeros). inv\
    \ is called once, at (n-1)!.\ntemplate<class T, class Convolution, class Inverse>\n\
    std::vector<T> taylor_shift(std::span<const T> f, const T& shift, const T& zero,\n\
    \                           const T& one, Convolution conv, Inverse inv) {\n \
    \   const std::size_t n = f.size();\n    if (n <= 1) return std::vector<T>(f.begin(),\
    \ f.end());\n    std::vector<T> fact(n, one), ifact(n, one), a(n, zero), b(n,\
    \ zero);\n    T integer = one;\n    for (std::size_t i=1; i<n; ++i) {\n      \
    \  fact[i] = fact[i-1]*integer;\n        integer = integer + one;\n    }\n   \
    \ if (fact.back() == zero) throw std::invalid_argument(\"Taylor shift requires\
    \ invertible factorial\");\n    ifact.back() = inv(fact.back());\n    integer\
    \ = integer - one;\n    for (std::size_t i=n-1; i>0; --i) {\n        ifact[i-1]\
    \ = ifact[i]*integer;\n        integer = integer - one;\n    }\n    T power =\
    \ one;\n    for (std::size_t i=0; i<n; ++i) {\n        a[n-1-i] = f[i]*fact[i];\n\
    \        b[i] = power*ifact[i];\n        power = power*shift;\n    }\n    auto\
    \ ab = conv(a, b);\n    for (std::size_t i=0; i<n; ++i)\n        a[i] = n-1-i\
    \ < ab.size() ? ab[n-1-i]*ifact[i] : zero;\n    return a;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/TaylorShift.hpp
  requiredBy:
  - tests/daily_ring_and_combinatorics.cpp
  timestamp: '2026-12-19 01:55:39+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-daily-polynomial-taylor-shift.test.cpp
documentation_of: daily/fps/TaylorShift.hpp
layout: document
title: "\u591A\u9805\u5F0F\u306E\u5E73\u884C\u79FB\u52D5"
---

多項式 $f(x)$ と定数 $c$ に対して、$f(x+c)$ の係数を求める。

## API

- `eez::daily::taylor_shift<T>(f,c,zero,one,conv,inv)`：入力と同じ長さの係数列を低次から返す。
- `conv(a,b)` は係数列の積を返す。積の末尾の零は省略できる。
- 長さ $N\ge2$ の場合、係数環で $(N-1)!$ が可逆であること。`inv` はその逆元を返す関数。
  階乗が0なら `invalid_argument`。合成数法では非零でも可逆とは限らないので、法と階乗が互いに素であることを呼び出し側で確認する。
- 係数は可換環の元で、`zero` と `one` はその零元と単位元。空列・定数は畳み込みも逆元も呼ばず、そのまま返す。

## 計算量

階乗で重み付けし、1回の畳み込みで変換する。畳み込みの時間を $M(N)$ として $O(M(N)+N)$ 時間に逆元計算1回。畳み込みを除く追加領域は $O(N)$。$N\le1$ は定数時間・空間。

~~~cpp
#include "daily/fps/TaylorShift.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    namespace ntt = eez::daily::ntt998;
    ntt::mint f[]{1,2,3};
    auto g = eez::daily::taylor_shift<ntt::mint>(
        f,2,0,1,ntt::convolution,[](ntt::mint v){ return v.inv(); });
    assert(g[0].val() == 17 && g[1].val() == 14 && g[2].val() == 3);
}
~~~
