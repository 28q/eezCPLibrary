---
title: 総和を保ちながら各下限を満たすための変更点を最少にする
documentation_of: ../../daily/algorithm/ConservedLowerBoundRepairs.hpp
---

元の整数列 $A$ と位置ごとの下限 $B$ に対し、総和を $A$ と等しく保ち、全要素を $B_i$ 以上にする。元と異なる位置の数を最小化する。

## API

`eez::daily::conserved_lower_bound_repairs(a,lower)`

可能なら完成値列と変更添字、不可能なら nullopt。 負の入力も可。変更添字は 0 始まり昇順。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ConservedLowerBoundRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=conserved_lower_bound_repairs({0,8,4},{5,2,4}); assert(q && q->changed.size()==2 && q->values[1]==3);
}
~~~

## 成立する理由

不足位置は必ず変える。余剰位置を一つ使うとその下限までしか払い出せないので、供給可能量が大きい順に不足が埋まるまで選ぶのが最少。最後の一つから必要分だけ引けば総和は保たれる。

**関連問題：** [KEYENCE2019C](https://atcoder.jp/contests/keyence2019/tasks/keyence2019_c)
