---
title: 有限体ファクトリが返す演算オブジェクト
documentation_of: ../../daily/math/FiniteExtensionField.hpp
---

<!-- eez:problem-statement -->

## 問題

有限体の演算モデルが与えられる。元の加減乗除、有限体の大きさ、モデル内の番号に対応する元を取得する。
同じ API を、素体・多項式基底・二次拡大などの表現で使う。

## 制約（適用条件）

モデルが体の公理を満たし、元の番号付けが正しいことは呼び出し側の前提。構築時には素数標数と正の次数を検査する。元の個数が $$2^{64}$$ を超えると `overflow_error`。

## API

通常は [FieldExtension](https://28q.github.io/eezCPLibrary/daily/math/FieldExtension.hpp.html) の
`prime_field<F>()`、`finite_field<F>(f)` など、表現に合ったファクトリを使う。
`FiniteExtensionField<Model>` を直接作る場合は、正しい有限体の演算と
`characteristic()`、`degree()`、`index(x)`、`from_index(i)` をモデルで与える。

- `K.cardinality()` は元の総数。$$2^{64}$$ も返せるように 128 ビット型を取る。
- `K.at(i)`：モデルの番号 $$i$$ の元。範囲外は `out_of_range`。
- `K.add(x,y)`、`K.mul(x,y)` などの基本演算はモデルが定める。

## 計算量

`cardinality()` は $$O(1)$$。`at(i)` は範囲判定に加えて、モデルの `from_index(i)` の時間を使う。
四則演算の計算量は表現ごとの説明を参照。

~~~cpp
#include "daily/math/FieldExtension.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>

int main() {
    using F = eez::daily::ModInt<7>;
    const auto k = eez::daily::prime_field<F>();
    assert(k.cardinality() == 7 && k.at(6) == F(6));
    assert(k.add(k.at(6), k.one()) == k.zero());
}
~~~
