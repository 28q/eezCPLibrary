---
title: 固定点指定と選択点の左右端拡張による最大選択数
documentation_of: ../../daily/algorithm/ExteriorSeatArrivalMaximum.hpp
---

各要求は固定の整数位置、現在の最左選択位置の一つ左、または最右選択位置の一つ右を指定する。要求順を自由に選べるとき、相異なる位置への最大割当数を求める。

## API

`eez::daily::exterior_seat_arrival_maximum(seats,preferences)`

利用可能な最大席数を返す。 固定席は 1 始まり、-1 は左、-2 は右を希望。無人時の -1 は右端、-2 は左端へ行く。範囲外・占有時は座れない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ExteriorSeatArrivalMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(exterior_seat_arrival_maximum(6,{-1,-1,-2,3,3})==4);
}
~~~

## 成立する理由

初客が可動型なら片方向にしか空席を広げられない。固定席から始めるならその席を軸に左型・右型を独立に詰められる。固定席に着く直前にはその側で固定客を先に入れると、可動客は空いている他の席に回せる。全ての固定軸と片側だけの計画を比較する。

**関連問題：** [CF1824A](https://codeforces.com/contest/1824/problem/A)
