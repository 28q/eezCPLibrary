---
title: 強制休止点を一つ外したときの最少休止回数
documentation_of: ../../daily/algorithm/ForcedStopSellerRemoval.hpp
---

位置 1 から終点に進み、開始点・指定の店・直前の休止から $D$ 進んだ位置で休む。一つだけ店を取り除いたときの最少休止回数を求める。

## API

`eez::daily::forced_stop_seller_removal(end,step,sellers)`

最少回数と、それを達成する全ての削除可能な店の入力添字。 位置は 1 始まり。店は一つ以上、昇順・重複なし。開始点の店を除いても開始時は休む。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(M)$ 時間、出力込み $O(M)$ 空間（$M$ 店）。

## 使用例

~~~cpp
#include "daily/algorithm/ForcedStopSellerRemoval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=forced_stop_seller_removal(8,3,{3,6}); assert(p.stops==3 && p.sellers.size()==2);
}
~~~

## 成立する理由

隣り合う二つの強制休止点間で何回休むかは距離だけで決まる。店一つの削除では両隣の二つの区間が一つにまとまるだけなので、元の回数にその差を反映する。

**関連問題：** [CF1858B](https://codeforces.com/contest/1858/problem/B)
