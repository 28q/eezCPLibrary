---
title: 順に指定倍数へ切り下げて目標範囲に入る初期値を求める
documentation_of: ../../daily/algorithm/FloorMultiplePreimage.hpp
---

非負整数を、指定順に各単位の倍数へ切り下げる。最終値が指定閉区間に入るような、上限以下の初期値をすべて求める。

## API

`eez::daily::floor_multiple_preimage(units, goal_lo, goal_hi, cap)`

該当初期値の閉区間。存在しない場合は `nullopt`。 全量は `uint64_t`。単位 0 や逆順の目標区間は `invalid_argument`。上限は初期値を含め各値に適用できる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/FloorMultiplePreimage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=floor_multiple_preimage({3,2},2,2,100); assert(p && p->first==3 && p->second==5);
}
~~~

## 成立する理由

一段戻すと、目標区間内の最小の倍数から最大の倍数＋単位−1 までがちょうど逆像になる。区間内に倍数がなければ空。全操作は非増加なので、初期値上限を毎段反映してよい。加算が上限を超えるか先に判定して 64-bit の折り返しを避ける。

**関連問題：** [AGC020B](https://atcoder.jp/contests/agc020/tasks/agc020_b)
