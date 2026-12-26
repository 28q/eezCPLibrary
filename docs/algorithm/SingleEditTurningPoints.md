---
title: 一点置換で厳密な山と谷を最少にする
documentation_of: ../../daily/algorithm/SingleEditTurningPoints.hpp
---

整数列の高々一箇所を任意の整数に置き換える。隣接二要素の双方より大きいか双方より小さい内点の個数を最小化する。

## API

`eez::daily::single_edit_turning_points(a)`

最小個数と置換する位置・値（変更不要なら位置は `-1`）。 端は極値に数えない。複数解のうち一つを返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、作業列 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SingleEditTurningPoints.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=single_edit_turning_points({1,3,1,3,1}); assert(p.count==0 && p.index==2 && p.value==3);
}
~~~

## 成立する理由

変更の影響は隣を含む三つの内点だけ。新しい値が両隣の間ならどちらかの境界へ動かしても極値を増やさず、外にあるときは近い境界まで戻せる。したがって左右隣の値のみを試せばよい。

**関連問題：** [CF1467B](https://codeforces.com/problemset/problem/1467/B)
