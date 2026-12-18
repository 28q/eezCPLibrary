---
title: Dirichlet 畳み込みから総和を復元 (SummatoryDeconvolution)
documentation_of: ../../daily/math/SummatoryDeconvolution.hpp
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
