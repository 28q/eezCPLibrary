---
title: 両端から取った順が厳密増加になる最長の取り出し列
documentation_of: ../../daily/algorithm/IncreasingDequeHarvest.hpp
---

整数列の左端か右端を一つずつ取り、取り出した値が狭義増加になるようにする。最大回数の取り方を求める。

## API

`eez::daily::increasing_deque_harvest(a)`

最長手順を L（左）と R（右）の文字列で返す。 負値・重複を許す。どちらからも続けられないと終了。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、出力 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/IncreasingDequeHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=increasing_deque_harvest({2,3,4,2}); assert(p=="LLL");
}
~~~

## 成立する理由

両端が異なれば、使えるうち小さい方を先にしても大きい方から始める続きは失われない。同値なら片方を取った後、反対の同値端は永久に使えないので、左右それぞれの増加する連続長を比較する。

**関連問題：** [CF1157C2](https://codeforces.com/contest/1157/problem/C2)
