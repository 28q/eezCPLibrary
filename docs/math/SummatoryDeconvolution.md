---
title: Dirichlet 畳み込みから総和を復元 (SummatoryDeconvolution)
documentation_of: ../../daily/math/SummatoryDeconvolution.hpp
---

数論的関数 f の小さい範囲の累積和に加えて、g と Dirichlet 畳み込み
g∗f の累積和が高速に求められるとき、f の大きな累積和を求めます。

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

空の表や短すぎる表は `std::invalid_argument` を送出します。
例えば g を恒等的に 1 とすれば、f がオイラーの φ 関数のとき
g∗f(k) = k、 f がメビウス関数のとき g∗f(k) = [k = 1] です。

畳み込みの総和を `H(x) = Σ_i g(i) F(floor(x/i))` と書くと、
i = 1 の項は F(x) です。残りを左からの積の順序を保ったまま H(x) から引きます。
同じ floor(x/i) を与える i の区間をまとめ、
x = floor(n/d) の順に必要な総和だけを保存します。
表と呼び出し先の用意を除き、 B < n で
O(n/√(B+1)) 回の環演算・累積和の呼び出し、
O(n/(B+1)) の追加領域です。C++20 で動作し、SIMD は不要です。
