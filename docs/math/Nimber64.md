---
title: 64ビット nimber の積と体演算
documentation_of: ../../daily/math/Nimber64.hpp
---

符号なし64ビット表現の Conway nimber に対して、nim 積・逆元・累乗などを求める。加減算は XOR。通常の整数の積や、他の多項式基底の $\mathrm{GF}(2^{64})$ の積に、同じビット列をそのまま渡しても一般には一致しない。

## API

`eez::daily` 名前空間にあります。

- `nim_product_64(a, b)`：2つの `uint64_t` の nim 積を `uint64_t` で返します。
- `Nimber64(x)` / `value()`：nimber を構築し、元の64ビット表現を取得します。既定値は0です。
- `+`、`-`、`*`、`/`、`==`：nimber の算術・等値比較。`inv()` は逆元です。
  0 の逆元と 0 による除算は `std::domain_error` を送出します。
- `pow(k)`：`uint64_t` の非負指数で累乗します。指数0は 0^0 を含めて1です。

```cpp
#include "daily/math/Nimber64.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    assert(nim_product_64(2, 2) == 3);
    const Nimber64 x(2), y(3);
    assert(x * y == Nimber64(1));
    assert(x + y == Nimber64(1));
    assert(y / x == Nimber64(2));
}
```

## アルゴリズムと計算量

ビット幅を半分ずつに分け、下位の nimber 体上の二次拡大として積を計算します。
幅 $2h$ の拡大で整数表現 $\Omega=2^h$ とすると、Conway の nim 積で $\Omega\otimes\Omega=\Omega\oplus 2^{h-1}$。この関係と加算の XOR により、3回の半幅積と1回の固定係数積に帰着します。

8ビット同士の積と固定係数積をバイト表で持ち、初回に一度だけ初期化します。
表の合計は69 KiB です。64ビット固定では初期化後の積は $O(1)$、$k\ge2$ の累乗は $O(\log k)$ 回の nim 積。逆元は指数 $2^{64}-2$ の固定回数の二分累乗で求める。SIMD や特定の命令セットには依存しません。

参考：J. H. Conway, *On Numbers and Games*。
検証：[Nim Product](https://judge.yosupo.jp/problem/nim_product_64)。
