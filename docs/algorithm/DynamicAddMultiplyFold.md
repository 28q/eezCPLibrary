---
title: 区間で加算か乗算を選んだ最大値を点更新付きで求める
documentation_of: ../../daily/algorithm/DynamicAddMultiplyFold.hpp
---

二つの正整数列 $A,B$ に点代入を行いつつ、指定区間を順に走査して $v+A_i$ または $vB_i$ を選んだ最終値を最大化する。

## API

`eez::daily::DynamicAddMultiplyFold(increments,factors)`

maximum(l,r,start) は半開区間の最大値。set_add(i,x), set_factor(i,x) が各列を更新する。 start は非負 uint64（既定0）。最大値が uint64 の上限を超えれば overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、更新 $O(\log N)$、照会は $B_i>1$ を通った個数 $S$ に対して $O((S+1)\log N)$。空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/DynamicAddMultiplyFold.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DynamicAddMultiplyFold q({5,2},{1,3}); assert(q.maximum(0,2)==15); q.set_factor(1,1); assert(q.maximum(0,2)==7);
}
~~~

## 成立する理由

両候補とも単調なので途中で小さい方を残す必要はない。倍率1の連続部分は加算和でまとめる。倍率2以上が来るたび正の値は少なくとも倍になるため、64ビットに収まる答えで現れる特別な位置は高々65。

**関連問題：** [ABC368G](https://atcoder.jp/contests/abc368/tasks/abc368_g)
