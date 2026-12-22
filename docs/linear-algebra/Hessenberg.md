---
title: 上ヘッセンベルグ相似変換と特性多項式
documentation_of: ../../daily/linear-algebra/Hessenberg.hpp
---

体上の正方行列を上ヘッセンベルグ行列（第1下対角線より下がゼロ）へ相似変換します。
上ヘッセンベルグ行列が既にある場合は、可換環上でも除算なしで特性多項式を計算できます。

## API

`eez::daily` 名前空間にあります。全ての行列は n×n、行優先の `std::span<const T>` で渡します。

- `upper_hessenberg<T>(n, a, zero, one, inverse, with_basis=false)`：
  体上で a に相似な H を `matrix` に返します。 `with_basis=true` の場合は
  `A*P=P*H` を満たす可逆な行列 P も `basis` に返します。
  `inverse(x)` は非ゼロ元 x の逆元を返してください。
- `hessenberg_characteristic_polynomial<T>(n, h, zero, one)`：
  既に上ヘッセンベルグ形の行列に対し、`det(XI-H)` の係数を定数項から最高次まで返します。
  除算は行わず、合成数を法とする環や零因子のある可換環でも利用できます。
- `characteristic_polynomial<T>(n, a, zero, one, inverse)`：
  体上の一般の行列の特性多項式を返します。内部で相似変換を行い、P は作りません。

空行列の特性多項式は `{one}` です。行列長が n² と一致しない場合や、
上ヘッセンベルグ専用 API に形が合わない行列を渡した場合は `std::invalid_argument` です。

```cpp
#include "daily/convolution/ntt998.hpp"
#include "daily/linear-algebra/Hessenberg.hpp"
#include <cassert>
#include <vector>

int main() {
    using eez::daily::ntt998::mint;
    const std::vector<mint> a{1, 2, 3, 4};
    const auto p = eez::daily::characteristic_polynomial<mint>(2, a, 0, 1,
        [](mint x) { return x.inv(); });
    assert((p == std::vector<mint>{-2, -5, 1}));
}
```

## アルゴリズムと計算量

行交換・行基本変形を行うたび、右から逆変換に相当する列操作を行うため、特性多項式を保ちます。
上ヘッセンベルグ形では、左上の主小行列の特性多項式を小さい順に作ります。
最後の列の各成分と第1下対角線上の連続積に対応する項を順に足し引きして、
次のサイズの多項式に更新します。

各処理は O(n³) 体／環演算、O(n²) メモリです。P の保存と更新は必要な場合だけ行います。

参考：[Rehman・Ipsen, La Budde's Method for Computing Characteristic Polynomials](https://arxiv.org/abs/1104.3769)。
検証：[Characteristic Polynomial](https://judge.yosupo.jp/problem/characteristic_polynomial)。
