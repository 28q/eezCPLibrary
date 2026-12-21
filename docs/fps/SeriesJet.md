---
title: 形式的冪級数の前進モード自動微分・方向微分
documentation_of: ../../daily/fps/SeriesJet.hpp
---

## 問題

複数の形式的冪級数を含む式から、値と各変数に関する偏微分を同時に求める。
たとえば $y=uv^2$ で u に h を、v に k を足すとき、一次の変化量 $hv^2+2uvk$ も計算できる。

## API

法 998244353。名前空間は `eez::daily::fps998`。n は打ち切り長で、次数 n 未満の係数を持つ。

- `SeriesJet::variable(a,n,id=0,count=1)` は値を a、id 番目の微分を 1、ほかを 0 にする。id は 0 始まり。
- `SeriesJet::constant(a,n)` は全変数について微分が 0。独立変数 x は係数列 `{0,1}` の定数として渡せる。
- `SeriesJet::seed(a,directions)` は方向ごとに任意の変化量を指定する。長さは a に合わせる。
- `value()` は値の参照、`partial(i)` は i 番目の方向微分のコピー。`size()` は打ち切り長、`dim()` は方向数。定数は方向数 0 で、どの方向の微分も零列。
- 加減乗除とスカラー演算、`pow(k), inv(), log(), exp()` が使える。k は非負 64 ビット整数。分母・逆元は定数項非零、log は 1、exp は 0 が必要。
- 演算する二つの値は精度をそろえる。方向数も定数を除いて一致させる。微分対象は式に渡す変数。x での微積分を行う場合には `Series` の diff / integral を使う。

## 計算量

値と方向微分を合わせた級数の本数を $R$、精度を $n$ とする。$n>0$ の加減算は $O(Rn)$ 時間、係数領域は $O(Rn)$。$n\ge2$ の積・商・逆元・対数・指数は $O(Rn\log n)$ 時間。$n\le1$ では各級数につき定数時間で、精度0でも級数の本数に比例する管理領域は必要。整数乗には指数のビット数に線形の計算が加わる。各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/SeriesJet.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    auto u=SeriesJet::variable({1,2},4,0,2);
    auto v=SeriesJet::variable({0,1},4,1,2);
    auto f=u*v.pow(2);
    assert(f.partial(0)==Series({0,0,1,0}));
    assert(f.partial(1)==Series({0,2,4,0}));
}
~~~
