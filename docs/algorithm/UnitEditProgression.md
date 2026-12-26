---
title: 各点を一度だけ1増減して等差列を最小費用で作る
documentation_of: ../../daily/algorithm/UnitEditProgression.hpp
---

整数列の各点をそのままにするか、一度だけ1増減する。方向と位置ごとの価格で、等差数列に直す最小費用を求める。

## API

`eez::daily::unit_edit_progression(a,down,up)`

最小費用 `cost` と等差列 `values`。不能なら `nullopt`。 方向別単価は非負。値は編集後に32ビット範囲外でもよい（64ビットで返す）。長さ・価格不正は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/UnitEditProgression.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=unit_edit_progression({1,3,6},{3,3,1},{3,3,3});
    assert(x && x->cost==1 && x->values.back()==5);
}
~~~

## 成立する理由

初めの二項の増減に9通りしかなく、その値を決めれば全項が一意に決まる。残りの各項と元の値との差が0または1以内なら価格を合計し、成立した候補の最小を取る。

**関連問題：** [CF978D](https://codeforces.com/problemset/problem/978/D)
