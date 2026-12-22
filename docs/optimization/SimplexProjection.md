---
title: 単体・L1 球へのユークリッド射影
documentation_of: ../../daily/optimization/SimplexProjection.hpp
---

## 問題

実ベクトル \\(y\\) と非負の値 \\(s\\) に対して、距離 $$\lVert x-y\rVert_2$$ が最小となる
ベクトル \\(x\\) を求める。制約は非負で総和が \\(s\\) の単体、
または絶対値和が \\(s\\) 以下の L1 球のどちらか。

## API

- `simplex_projection(y,mass=1)`: \\(x_i\ge0,\ \sum_i x_i=\mathrm{mass}\\) への射影。
  質量が 0 ならゼロベクトル。空入力に正の質量を要求すると std::invalid_argument。
- `l1_ball_projection(y,radius=1)`: \\(\sum_i |x_i|\le\mathrm{radius}\\) への射影。
  入力がすでに球の中ならそのまま返す。外なら絶対値を単体へ射影し、元の符号を戻す。

入力は `span<const long double>`、出力は元の順序の `vector<long double>`。
座標と質量・半径が有限で、質量・半径は非負であること。違反は `std::invalid_argument`。
質量・半径が0の場合も入力を検査する。空入力へのL1球射影は任意の有効な半径で空配列。
浮動小数点のため、計算後の総和がビット単位で指定値と一致する保証はない。
極小の質量を多数の要素に分けると、個別の値が表現範囲を下回る場合がある。

## 計算量

座標数 \\(N\\) に対して、時間 \\(O(N\log N)\\)、補助空間 \\(O(N)\\)。
質量0の単体射影と、すでに球内にあるL1球射影は整列せず時間 $O(N)$。
KKT 条件から単体への解は \\(x_i=\max(0,y_i-\theta)\\)。
大きい座標から降順に並べ、隣接座標の差の分だけ有効な座標を引き上げる。
大きな共通オフセットのある場合も、丸められた大きな \\(\theta\\) を直接引く代わりに
近い有効座標との差を使う。

## 使用例

~~~cpp
#include "daily/optimization/SimplexProjection.hpp"
#include <cassert>
int main() {
    const std::vector<long double> y{2,1,0};
    const auto p=eez::daily::simplex_projection(y,2);
    assert((p==std::vector<long double>{1.5L,0.5L,0}));
}
~~~
