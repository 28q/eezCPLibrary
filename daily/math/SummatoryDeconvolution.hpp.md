---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/summatory_deconvolution.cpp
    title: tests/summatory_deconvolution.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-sum-of-totient-function.test.cpp
    title: verify/verify-yosupo-math/yosupo-sum-of-totient-function.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/SummatoryDeconvolution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/SummatoryDeconvolution.hpp
  bundledCode: "#line 2 \"daily/math/SummatoryDeconvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SummatoryDeconvolution.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// small[x] = sum_{i<=x} f(i),\
    \ g_sum and h_sum are prefix sums of\n// g and g*f (Dirichlet convolution), where\
    \ g(1) is the ring identity.\ntemplate<class T,class G,class H>\nT summatory_deconvolution(std::uint64_t\
    \ n,std::span<const T> small,G g_sum,H h_sum) {\n    using U=std::uint64_t;\n\
    \    if (small.empty()) throw std::invalid_argument(\"empty prefix table\");\n\
    \    const U b=small.size()-1;\n    if (n<=b) return small[n];\n    const U d_max=n/(b+1);\n\
    \    if (b+1<=d_max) throw std::invalid_argument(\"need floor(sqrt(n)) prefixes\"\
    );\n    std::vector<T> high;\n    if (d_max>=high.max_size()) throw std::length_error(\"\
    too many quotient states\");\n    high.assign(std::size_t(d_max)+1,small[0]);\n\
    \    for (U d=d_max;d;--d) {\n        const U x=n/d;\n        T value=h_sum(x);\n\
    \        for (U i=2;i<=x;) {\n            const U q=x/i,j=x/q;\n            //\
    \ floor(floor(n/d)/i)=floor(n/(d*i)). If q>b, d*i<=d_max.\n            const T&\
    \ f=q<=b ? small[q] : high[d*i];\n            value=value-(g_sum(j)-g_sum(i-1))*f;\n\
    \            if (j==x) break; // avoid overflowing j+1 when x=UINT64_MAX\n   \
    \         i=j+1;\n        }\n        high[d]=value;\n    }\n    return high[1];\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SummatoryDeconvolution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/SummatoryDeconvolution.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// small[x] = sum_{i<=x} f(i),\
    \ g_sum and h_sum are prefix sums of\n// g and g*f (Dirichlet convolution), where\
    \ g(1) is the ring identity.\ntemplate<class T,class G,class H>\nT summatory_deconvolution(std::uint64_t\
    \ n,std::span<const T> small,G g_sum,H h_sum) {\n    using U=std::uint64_t;\n\
    \    if (small.empty()) throw std::invalid_argument(\"empty prefix table\");\n\
    \    const U b=small.size()-1;\n    if (n<=b) return small[n];\n    const U d_max=n/(b+1);\n\
    \    if (b+1<=d_max) throw std::invalid_argument(\"need floor(sqrt(n)) prefixes\"\
    );\n    std::vector<T> high;\n    if (d_max>=high.max_size()) throw std::length_error(\"\
    too many quotient states\");\n    high.assign(std::size_t(d_max)+1,small[0]);\n\
    \    for (U d=d_max;d;--d) {\n        const U x=n/d;\n        T value=h_sum(x);\n\
    \        for (U i=2;i<=x;) {\n            const U q=x/i,j=x/q;\n            //\
    \ floor(floor(n/d)/i)=floor(n/(d*i)). If q>b, d*i<=d_max.\n            const T&\
    \ f=q<=b ? small[q] : high[d*i];\n            value=value-(g_sum(j)-g_sum(i-1))*f;\n\
    \            if (j==x) break; // avoid overflowing j+1 when x=UINT64_MAX\n   \
    \         i=j+1;\n        }\n        high[d]=value;\n    }\n    return high[1];\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/SummatoryDeconvolution.hpp
  requiredBy:
  - tests/summatory_deconvolution.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-sum-of-totient-function.test.cpp
documentation_of: daily/math/SummatoryDeconvolution.hpp
layout: document
title: "Dirichlet \u7573\u307F\u8FBC\u307F\u304B\u3089\u7DCF\u548C\u3092\u5FA9\u5143\
  \ (SummatoryDeconvolution)"
---

## 問題

数論的関数 $f$ の先頭の累積和と、$g$ および Dirichlet 畳み込み $g*f$ の累積和を返す関数が与えられる。$n$ に対して $\sum_{k=1}^n f(k)$ を求める。

```cpp
#include "daily/math/SummatoryDeconvolution.hpp"
#include <array>

int main() {
    std::array<long long, 2> small{0, 1}; // μ(1) = 1
    auto g = [](std::uint64_t x) { return static_cast<long long>(x); };
    auto h = [](std::uint64_t x) { return x ? 1LL : 0LL; };
    return eez::daily::summatory_deconvolution(
        3, std::span<const long long>(small), g, h) != -1;
}
```

## API

`eez::daily::summatory_deconvolution(n, small, g_sum, h_sum)` は
`F(n) = Σ_{1≤k≤n} f(k)` を返します。 n と問い合わせ引数は
`std::uint64_t` です。

- `small` は `std::span<const T>` で、F(0) から F(B) までを渡します。
  F(0) は加法単位元、B は少なくとも floor(√n) とします。
  n が表の範囲内なら、呼び出し可能オブジェクトは使わず直接返します。
- `g_sum(x)` は g の累積和、`h_sum(x)` は g∗f の累積和を返します。
  g(1) は乗法単位元とします。
- T は環の元として、コピー・代入・減算・乗算ができる型を渡します。
  積の順序は `g(i) * f(j)` です。演算自体の表現範囲は呼び出し側で管理します。

空の表や短すぎる表は `std::invalid_argument` を送出します。$n=0$ でも `small[0]` は必要です。
右辺の各累積和は照会時に呼び出されます。特に `g_sum` の照会順は非単調なので、昇順の照会だけに対応する実装は使えません。
例えば g を恒等的に 1 とすれば、f がオイラーの φ 関数のとき
g∗f(k) = k、 f がメビウス関数のとき g∗f(k) = [k = 1] です。

畳み込みの総和を `H(x) = Σ_i g(i) F(floor(x/i))` と書くと、
i = 1 の項は F(x) です。残りを左からの積の順序を保ったまま H(x) から引きます。
同じ floor(x/i) を与える i の区間をまとめ、
x = floor(n/d) の順に必要な総和だけを保存します。
## 計算量

$B<n$ のとき、表の準備を除き環演算と `g_sum` は $O(n/\sqrt{B+1})$ 回。
`h_sum` はちょうど $\lfloor n/(B+1)\rfloor$ 回で、追加領域は $O(n/(B+1))$。
$B\ge n$ のとき、表引き1回で終わります。C++20 で動作し、SIMD は不要です。
