---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: fast/math/QuotientSeries.hpp
    title: "\u5546\u96C6\u5408\u4E0A\u306E\u30C7\u30A3\u30EA\u30AF\u30EC\u7573\u307F\
      \u8FBC\u307F\u30FB\u9006\u5143\u30FB\u51AA\u30FB\u5BFE\u6570\u30FB\u6307\u6570\
      \uFF08\u5BFE\u6570 NTT\uFF09"
  - icon: ':warning:'
    path: fast/math/QuotientSeriesAvx2.hpp
    title: fast/math/QuotientSeriesAvx2.hpp
  - icon: ':warning:'
    path: tests/quotient_algebra.cpp
    title: tests/quotient_algebra.cpp
  - icon: ':warning:'
    path: tests/quotient_series.cpp
    title: tests/quotient_series.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-dirichlet-convolution-and-prefix-sums.test.cpp
    title: verify/verify-yosupo-math/yosupo-dirichlet-convolution-and-prefix-sums.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-dirichlet-inverse-and-prefix-sums.test.cpp
    title: verify/verify-yosupo-math/yosupo-dirichlet-inverse-and-prefix-sums.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/math/QuotientAlgebra.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/math/QuotientAlgebra.hpp
  bundledCode: "#line 2 \"fast/math/QuotientAlgebra.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/math/QuotientAlgebra.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Prefix tables indexed by the\
    \ increasing distinct positive quotients of n.\n// Multiplication is Dirichlet\
    \ convolution, not entrywise multiplication.\n// The coefficient ring may be noncommutative.\n\
    template<class T>\nclass QuotientAlgebra {\n    using U = std::uint64_t;\n   \
    \ using Vec = std::vector<T>;\n    U n_;\n    int low_, high_;\n    std::vector<U>\
    \ reciprocal_;\n\n    void check(const Vec& a) const {\n        if (a.size() !=\
    \ std::size_t(size()))\n            throw std::invalid_argument(\"QuotientAlgebra:\
    \ shape\");\n    }\n    template<bool Reverse>\n    static T mul(const T& a,const\
    \ T& b) {\n        if constexpr (Reverse) return b*a;\n        else return a*b;\n\
    \    }\nprotected:\n    // g is either the other operand or the output currently\
    \ being solved.\n    template<bool Solve, bool Reverse, class SmallProduct = std::nullptr_t>\n\
    \    Vec run(const Vec& f,const Vec& rhs,const T& unit,SmallProduct small = nullptr)\
    \ const {\n        check(f);\n        check(rhs);\n        if constexpr (Solve)\
    \ {\n            if (!(unit*f[0] == T(1)) || !(f[0]*unit == T(1)))\n         \
    \       throw std::invalid_argument(\"QuotientAlgebra: inverse\");\n        }\n\
    \        Vec a(low_+1,T(0)), b(low_+1,T(0)), out(size(),T(0));\n        for (int\
    \ i = 1; i <= low_; ++i) {\n            a[i] = i == 1 ? f[0] : f[i-1]-f[i-2];\n\
    \            b[i] = i == 1 ? rhs[0] : rhs[i-1]-rhs[i-2];\n        }\n        //\
    \ Sieve small coefficients. For division, b[i] first holds\n        // the unaccounted\
    \ part of the right hand side, then becomes g(i).\n        for (int i = 1; i <=\
    \ low_; ++i) {\n            int end = low_/i;\n            if constexpr (Solve)\
    \ {\n                b[i] = mul<Reverse>(unit,b[i]);\n                out[i-1]\
    \ = b[i];\n                for (int j = 2; j <= end; ++j)\n                  \
    \  b[i*j] = b[i*j]-mul<Reverse>(a[j],b[i]);\n            } else {\n          \
    \      for (int j = 1; j <= end; ++j)\n                    out[i*j-1] = out[i*j-1]+a[j]*b[i];\n\
    \            }\n        }\n        for (int i = 1; i < low_; ++i) out[i] = out[i]+out[i-1];\n\
    \n        const Vec& g = Solve ? out : rhs;\n        if constexpr (!std::is_same_v<SmallProduct,std::nullptr_t>)\
    \ {\n            // small supplies the i,j <= low_ rectangle at all remaining\
    \ points.\n            if constexpr (Reverse) small(b,a,out);\n            else\
    \ small(a,b,out);\n            for (int d = high_; d > 0; --d) {\n           \
    \     int row = size()-d;\n                // At most one index can exceed low_.\
    \ Isolate a[1]*g[row].\n                T z = out[row]+mul<Reverse>(f[row]-f[low_-1],b[1])\n\
    \                              -mul<Reverse>(a[1],g[low_-1]);\n              \
    \  for (int i = 2; i <= high_/d; ++i) {\n                    int j = size()-i*d;\n\
    \                    z = z+mul<Reverse>(a[i],g[j]-g[low_-1])\n               \
    \          +mul<Reverse>(f[j]-f[low_-1],b[i]);\n                }\n          \
    \      if constexpr (Solve) out[row] = mul<Reverse>(unit,rhs[row]-z);\n      \
    \          else out[row] = z+a[1]*g[row];\n            }\n            return out;\n\
    \        }\n        int root = 1;\n        for (int d = high_; d > 0; --d) {\n\
    \            U x = n_/d;\n            while (U(root+1)*(root+1) <= x) ++root;\n\
    \            int row = size()-d;\n            // Hyperbola split at floor(sqrt(x));\
    \ keep the term\n            // f(1)*G(x) separate, since G(x) may still be unknown.\n\
    \            T z = mul<Reverse>(f[row],b[1])-mul<Reverse>(f[root-1],g[root-1]);\n\
    \            int split = high_/d;\n            for (int i = 2; i <= split; ++i)\
    \ {\n                int j = size()-i*d;\n                z = z+mul<Reverse>(a[i],g[j])+mul<Reverse>(f[j],b[i]);\n\
    \            }\n            for (int i = split+1; i <= root; ++i) {\n        \
    \        // x*i < 2^63, so the rounded-up reciprocal is exact here.\n        \
    \        int j = int((__uint128_t(x)*reciprocal_[i])>>64)-1;\n               \
    \ z = z+mul<Reverse>(a[i],g[j])+mul<Reverse>(f[j],b[i]);\n            }\n    \
    \        if constexpr (Solve) out[row] = mul<Reverse>(unit,rhs[row]-z);\n    \
    \        else out[row] = z+a[1]*g[row];\n        }\n        return out;\n    }\n\
    \npublic:\n    explicit QuotientAlgebra(U n) : n_(n), low_(1) {\n        if (!n)\
    \ throw std::invalid_argument(\"QuotientAlgebra: zero\");\n        if (n >= (U(1)<<42))\
    \ throw std::length_error(\"QuotientAlgebra: size\");\n        while (U(low_+1)*(low_+1)\
    \ <= n) ++low_;\n        high_ = int(n/(low_+1));\n        reciprocal_.resize(low_+1);\n\
    \        for (int i = 2; i <= low_; ++i) reciprocal_[i] = ~U(0)/i+1;\n    }\n\n\
    \    int size() const { return low_+high_; }\n    U point(int i) const {\n   \
    \     if (i < 0 || i >= size()) throw std::out_of_range(\"QuotientAlgebra: index\"\
    );\n        return i < low_ ? U(i+1) : n_/(size()-i);\n    }\n    int index(U\
    \ x) const {\n        if (x > 0 && x <= U(low_)) return int(x)-1;\n        if\
    \ (x > U(low_) && x <= n_) {\n            U d = n_/x;\n            if (n_/d ==\
    \ x) return size()-int(d);\n        }\n        throw std::out_of_range(\"QuotientAlgebra:\
    \ not a quotient\");\n    }\n\n    Vec product(const Vec& f,const Vec& g) const\
    \ {\n        return run<false,false>(f,g,T(1));\n    }\n    // Return g such that\
    \ f*g=h. Supply the two-sided inverse of f(1).\n    Vec solve_left(const Vec&\
    \ f,const Vec& h,const T& unit) const {\n        return run<true,false>(f,h,unit);\n\
    \    }\n    // Return g such that g*f=h.\n    Vec solve_right(const Vec& f,const\
    \ Vec& h,const T& unit) const {\n        return run<true,true>(f,h,unit);\n  \
    \  }\n    Vec inverse(const Vec& f,const T& unit) const {\n        return solve_left(f,Vec(size(),T(1)),unit);\n\
    \    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/math/QuotientAlgebra.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/math/QuotientAlgebra.hpp.html\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Prefix tables indexed by the\
    \ increasing distinct positive quotients of n.\n// Multiplication is Dirichlet\
    \ convolution, not entrywise multiplication.\n// The coefficient ring may be noncommutative.\n\
    template<class T>\nclass QuotientAlgebra {\n    using U = std::uint64_t;\n   \
    \ using Vec = std::vector<T>;\n    U n_;\n    int low_, high_;\n    std::vector<U>\
    \ reciprocal_;\n\n    void check(const Vec& a) const {\n        if (a.size() !=\
    \ std::size_t(size()))\n            throw std::invalid_argument(\"QuotientAlgebra:\
    \ shape\");\n    }\n    template<bool Reverse>\n    static T mul(const T& a,const\
    \ T& b) {\n        if constexpr (Reverse) return b*a;\n        else return a*b;\n\
    \    }\nprotected:\n    // g is either the other operand or the output currently\
    \ being solved.\n    template<bool Solve, bool Reverse, class SmallProduct = std::nullptr_t>\n\
    \    Vec run(const Vec& f,const Vec& rhs,const T& unit,SmallProduct small = nullptr)\
    \ const {\n        check(f);\n        check(rhs);\n        if constexpr (Solve)\
    \ {\n            if (!(unit*f[0] == T(1)) || !(f[0]*unit == T(1)))\n         \
    \       throw std::invalid_argument(\"QuotientAlgebra: inverse\");\n        }\n\
    \        Vec a(low_+1,T(0)), b(low_+1,T(0)), out(size(),T(0));\n        for (int\
    \ i = 1; i <= low_; ++i) {\n            a[i] = i == 1 ? f[0] : f[i-1]-f[i-2];\n\
    \            b[i] = i == 1 ? rhs[0] : rhs[i-1]-rhs[i-2];\n        }\n        //\
    \ Sieve small coefficients. For division, b[i] first holds\n        // the unaccounted\
    \ part of the right hand side, then becomes g(i).\n        for (int i = 1; i <=\
    \ low_; ++i) {\n            int end = low_/i;\n            if constexpr (Solve)\
    \ {\n                b[i] = mul<Reverse>(unit,b[i]);\n                out[i-1]\
    \ = b[i];\n                for (int j = 2; j <= end; ++j)\n                  \
    \  b[i*j] = b[i*j]-mul<Reverse>(a[j],b[i]);\n            } else {\n          \
    \      for (int j = 1; j <= end; ++j)\n                    out[i*j-1] = out[i*j-1]+a[j]*b[i];\n\
    \            }\n        }\n        for (int i = 1; i < low_; ++i) out[i] = out[i]+out[i-1];\n\
    \n        const Vec& g = Solve ? out : rhs;\n        if constexpr (!std::is_same_v<SmallProduct,std::nullptr_t>)\
    \ {\n            // small supplies the i,j <= low_ rectangle at all remaining\
    \ points.\n            if constexpr (Reverse) small(b,a,out);\n            else\
    \ small(a,b,out);\n            for (int d = high_; d > 0; --d) {\n           \
    \     int row = size()-d;\n                // At most one index can exceed low_.\
    \ Isolate a[1]*g[row].\n                T z = out[row]+mul<Reverse>(f[row]-f[low_-1],b[1])\n\
    \                              -mul<Reverse>(a[1],g[low_-1]);\n              \
    \  for (int i = 2; i <= high_/d; ++i) {\n                    int j = size()-i*d;\n\
    \                    z = z+mul<Reverse>(a[i],g[j]-g[low_-1])\n               \
    \          +mul<Reverse>(f[j]-f[low_-1],b[i]);\n                }\n          \
    \      if constexpr (Solve) out[row] = mul<Reverse>(unit,rhs[row]-z);\n      \
    \          else out[row] = z+a[1]*g[row];\n            }\n            return out;\n\
    \        }\n        int root = 1;\n        for (int d = high_; d > 0; --d) {\n\
    \            U x = n_/d;\n            while (U(root+1)*(root+1) <= x) ++root;\n\
    \            int row = size()-d;\n            // Hyperbola split at floor(sqrt(x));\
    \ keep the term\n            // f(1)*G(x) separate, since G(x) may still be unknown.\n\
    \            T z = mul<Reverse>(f[row],b[1])-mul<Reverse>(f[root-1],g[root-1]);\n\
    \            int split = high_/d;\n            for (int i = 2; i <= split; ++i)\
    \ {\n                int j = size()-i*d;\n                z = z+mul<Reverse>(a[i],g[j])+mul<Reverse>(f[j],b[i]);\n\
    \            }\n            for (int i = split+1; i <= root; ++i) {\n        \
    \        // x*i < 2^63, so the rounded-up reciprocal is exact here.\n        \
    \        int j = int((__uint128_t(x)*reciprocal_[i])>>64)-1;\n               \
    \ z = z+mul<Reverse>(a[i],g[j])+mul<Reverse>(f[j],b[i]);\n            }\n    \
    \        if constexpr (Solve) out[row] = mul<Reverse>(unit,rhs[row]-z);\n    \
    \        else out[row] = z+a[1]*g[row];\n        }\n        return out;\n    }\n\
    \npublic:\n    explicit QuotientAlgebra(U n) : n_(n), low_(1) {\n        if (!n)\
    \ throw std::invalid_argument(\"QuotientAlgebra: zero\");\n        if (n >= (U(1)<<42))\
    \ throw std::length_error(\"QuotientAlgebra: size\");\n        while (U(low_+1)*(low_+1)\
    \ <= n) ++low_;\n        high_ = int(n/(low_+1));\n        reciprocal_.resize(low_+1);\n\
    \        for (int i = 2; i <= low_; ++i) reciprocal_[i] = ~U(0)/i+1;\n    }\n\n\
    \    int size() const { return low_+high_; }\n    U point(int i) const {\n   \
    \     if (i < 0 || i >= size()) throw std::out_of_range(\"QuotientAlgebra: index\"\
    );\n        return i < low_ ? U(i+1) : n_/(size()-i);\n    }\n    int index(U\
    \ x) const {\n        if (x > 0 && x <= U(low_)) return int(x)-1;\n        if\
    \ (x > U(low_) && x <= n_) {\n            U d = n_/x;\n            if (n_/d ==\
    \ x) return size()-int(d);\n        }\n        throw std::out_of_range(\"QuotientAlgebra:\
    \ not a quotient\");\n    }\n\n    Vec product(const Vec& f,const Vec& g) const\
    \ {\n        return run<false,false>(f,g,T(1));\n    }\n    // Return g such that\
    \ f*g=h. Supply the two-sided inverse of f(1).\n    Vec solve_left(const Vec&\
    \ f,const Vec& h,const T& unit) const {\n        return run<true,false>(f,h,unit);\n\
    \    }\n    // Return g such that g*f=h.\n    Vec solve_right(const Vec& f,const\
    \ Vec& h,const T& unit) const {\n        return run<true,true>(f,h,unit);\n  \
    \  }\n    Vec inverse(const Vec& f,const T& unit) const {\n        return solve_left(f,Vec(size(),T(1)),unit);\n\
    \    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/math/QuotientAlgebra.hpp
  requiredBy:
  - tests/quotient_series.cpp
  - tests/quotient_algebra.cpp
  - fast/math/QuotientSeries.hpp
  - fast/math/QuotientSeriesAvx2.hpp
  timestamp: '2026-12-30 19:08:13+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-dirichlet-inverse-and-prefix-sums.test.cpp
  - verify/verify-yosupo-math/yosupo-dirichlet-convolution-and-prefix-sums.test.cpp
documentation_of: fast/math/QuotientAlgebra.hpp
layout: document
title: "\u5546\u96C6\u5408\u4E0A\u306E Dirichlet \u7573\u307F\u8FBC\u307F\u30FB\u9664\
  \u7B97\u3068\u7D2F\u7A4D\u548C"
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 整数 N と、異なる商 x=⌊N/d⌋ ごとの F(x)=Σ(i≤x) f(i)、G(x)=Σ(i≤x) g(i) が与えられます。

### 求めるもの

- 同じ商 x ごとに、Σ(ab≤x) f(a)g(b) を返します。入力表の同じ位置を掛けるだけではありません。

## 制約（適用条件）

- 1 ≤ N < 2^42。入力の順序は商の昇順です。
- 非可換でも積順を保ちます。除算・逆元には先頭係数の両側逆元が必要です。

対数 NTT による積・左右の除算・逆元と、冪・対数・指数・合成は [商集合上のディリクレ級数](https://28q.github.io/eezCPLibrary/fast/math/QuotientSeries.hpp.html) を参照。入力表の形式は共通です。

## API

`eez::fast::QuotientAlgebra<T> q(N)`。 `size()` は商の種類数、`point(i)` は昇順で 0 始まりの商、`index(x)` は存在する商の厳密な逆で、前後の商に丸めない。`size()`、`point(i)`、`index(x)` は定数時間。`product(f,g)` は $f*g$ の累積和表。入力は `std::vector<T>` で、位置 $i$ には `q.point(i)` 以下の元の係数の和を入れる。要素ごとの積ではない。

- `solve_left(f,h,unit)`：$f*g=h$ を満たす $g$。
- `solve_right(f,h,unit)`：$g*f=h$ を満たす $g$。
- `inverse(f,unit)`：Dirichlet 逆元の累積和表。Dirichlet の単位元の表は全位置が1（係数では最初だけが1）。`unit` は渡した因子の先頭係数 $f(1)$ の両側逆元でなければならない。

`T` は 0,1、加減算、順序付き積、等値比較を備える環の型。乗法は非可換でもよい。次元や逆元が不正、または $N=0$ は `std::invalid_argument`、範囲外の商・添字は `std::out_of_range`、$N\ge2^{42}$ は `std::length_error`。中間値のオーバーフローは呼び出し側の型で防ぐ。

```cpp
#include "fast/math/QuotientAlgebra.hpp"
#include <cassert>
#include <vector>
int main() {
    eez::fast::QuotientAlgebra<long long> q(6);
    std::vector<long long> one;
    for(int i=0;i<q.size();++i)one.push_back(q.point(i));
    auto divisors=q.product(one,one);
    assert(divisors.back()==14);
    assert(q.solve_left(one,divisors,1)==one);
}
```

## アルゴリズム

商集合は正の整数で割って床を取る操作で閉じる。小さい点は係数の差分から通常の約数篩。残りは各点 $x$ で $r=\lfloor\sqrt x\rfloor$ として、積が $x$ 以下の組を左または右の添字が $r$ 以下の 2 群へ分け、共通の $r\times r$ 長方形を 1 回引く。左右で係数の積順は変えない。除算では未知の累積和に掛かる先頭係数の項を分離し、残りは既知の小さい点だけで計算して適切な側から逆元を掛ける。

大きい点の処理量は $\sum_{d\le\sqrt N} O(\sqrt{N/d})$。小さい商を求める際、切り上げた 64 ビット逆数との積を使う。$x i<2^{63}$ の範囲では誤差が $1/i$ 未満で床を変えない。

## 計算量

- 構築・格納：$O(\sqrt N)$。
- 積・左右の除算・逆元：$O(N^{3/4})$ 時間、$O(\sqrt N)$ 空間。

整数の比較や環演算は定数時間として数えます。

## 検証・計測

独立 1,836 例と 300,000 境界チェック。Library Checker の Dirichlet Convolution and Prefix Sums 24 件・Inverse and Prefix Sums 25 件はローカルで検証した。公式ケースは法 998244353 のスカラーに限る。各ケース 30 秒枠のローカル単独計測では積 9.810 秒・約 40 MiB、逆元 8.828 秒で、環境によっては問題の実行時間制限に近い。オンライン提出はしていない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 シード中央値。$N=10^8$ の 19,999 全点で積 10.8 ms 対単純な商の区間分割 43.8 ms。$N=10^{10}$ の 199,999 点で積 0.317 秒、左右の除算 0.314 / 0.329 秒、ピーク約 8.4 MiB（積を 128 点で独立照合、左右の復元は全点）。片方が Dirichlet 単位元と分かるなら単に入力をコピーする方が圧倒的に速い（$N=10^9$ で 2 回、0.267 ms 対汎用積 110 ms）。
