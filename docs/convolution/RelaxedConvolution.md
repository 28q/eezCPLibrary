---
title: 逐次入力から畳み込みを一係数ずつ求める (RelaxedConvolution)
documentation_of: ../../daily/convolution/RelaxedConvolution.hpp
---

二つの係数列を先頭から一項ずつ入力し、新しく確定した畳み込み係数を
その場で取り出します。後続の入力が先に計算した係数に依存する
漸化式や形式的冪級数の演算にも使えます。

```cpp
#include "daily/convolution/RelaxedConvolution.hpp"

int main() {
    auto direct = [](std::span<const int> a, std::span<const int> b) {
        std::vector<int> c(a.size() + b.size() - 1);
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = 0; j < b.size(); ++j) c[i + j] += a[i] * b[j];
        return c;
    };
    eez::daily::RelaxedConvolution r(0, direct);
    int catalan = 1;
    for (int expected : {1, 2, 5, 14, 42}) {
        catalan = r.push(catalan, catalan); // C[t+1] = sum C[i] * C[t-i]
        if (catalan != expected) return 1;
    }
}
```

## API

型名は `eez::daily::RelaxedConvolution<T, Convolution, Add, Multiply>`。
`RelaxedConvolution(zero, convolution, add, multiply)` の zero は
加法単位元で、加法と乗法は末尾二引数の省略時には `+` と `*` を使います。
加法は結合的かつ可換である必要がありますが、乗法は非可換でも使えます。
`convolution` には、直接計算と同じ単位元・加法・乗法を使う実装を渡してください。
`push` が例外を送出すると内部状態が途中まで更新されていることがあるため、
以後はそのインスタンスを使わず、必要なら最初から作り直してください。

- `T push(const T& a, const T& b)`: 時点 t の入力を一組追加し、
  `c[t] = Σ a[i] * b[t-i]` を値として返します。
  添字はいずれも 0 始まりです。
- `std::size_t size() const`: 追加した組数です。
- `convolution` は同じ長さ W の二つの `std::span<const T>` を受け取り、
  左入力 × 右入力の畳み込みを、長さ 2W−1 の添字付き列として返します。
  戻り値の長さが違う場合は `std::length_error` を送出します。
  W ≤ 32 のブロックは直接計算します。
  例として mod 998244353 では同ライブラリの daily NTT を渡せます。

[Relaxed multiplication](https://www.texmacs.org/joris/relax4.dvi) の考え方で、
両方の添字が正の各積を、小さい方の添字を含む長さ W の二進ブロックに割り振ります。
対応する大きい方のブロックが入力されたら、最初の寄与が必要になる前に
まとめて計算します。添字 0 が関わる積だけは `push` 内で直接加えます。

N 項に対し、長さ W の畳み込みの計算量を M(W) とすると、
総計 O(N Σ_{W=2^j≤N} M(W)/W) 時間、ライブラリ自身の領域は O(N) です。
二進境界をまたぐ一回の `push` では、複数スケールの計算が集中します。
C++20 で動作し、SIMD は不要です。
