---
title: 二元二次形式の Walsh 値と真理値個数
documentation_of: ../../daily/linear-algebra/BinaryQuadraticSpectrum.hpp
---

## 問題

$$\mathbb F_2$$ 上の二次多項式と周波数マスクが与えられる。線形項を加えた式の 0・1 の個数、または対応する Walsh 値を求める。

## API

`BinaryQuadraticSpectrum(upper,linear,constant), walsh(frequency), counts(frequency)`

$$d$$ 行を渡し、各行のビット $$j>i$$ を二次項 $$x_ix_j$$ の係数とする。$$d\le64$$。
`linear` は一次項、`constant` は定数項。照会時のマスクで一次項に内積を加える。
`walsh` は 0 または符号と 2 の指数で表した値。`counts` は 0 と 1 の個数で、個数が $$2^{64}$$ のときは `two_to_64=true`。それ以外は `value` に個数を返す。

## 計算量

構築 $$O(d^2)$$、照会と領域 $$O(d)$$

## 使用例

~~~cpp
#include "daily/linear-algebra/BinaryQuadraticSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint64_t> q{2,0};
    const eez::daily::BinaryQuadraticSpectrum form(q);
    const auto h=form.counts();
    assert(h[0].value==3 && h[1].value==1);
}
~~~
