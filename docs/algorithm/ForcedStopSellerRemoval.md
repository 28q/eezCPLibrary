---
title: 固定間隔と指定点での訪問を一件除外したときの最小訪問回数
documentation_of: ../../daily/algorithm/ForcedStopSellerRemoval.hpp
---

位置1から終点へ進み、指定点または直前訪問位置から D 離れた位置で必ず訪問する。指定点をちょうど1個取り除いたときの最小訪問回数を求める。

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
