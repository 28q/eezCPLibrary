---
title: 全区間和から異なるK区間を選んだANDを最大にする
documentation_of: ../../daily/algorithm/SelectedSubarraySumBitAnd.hpp
---

非負整数列の非空連続区間から相異なる $K$ 個を選ぶ。各区間の和のビット AND を最大化する。

## API

`eez::daily::selected_subarray_sum_bit_and(a,k)`

最大 AND とそれを実現する $K$ 個の半開区間。区間の重なりは許す。 $1\le K\le N(N+1)/2$。区間和を列挙するため短めの配列向け。CF981D の全体分割とは異なり、未選択・重なりを許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((B+1)N^2)$ 時間、$O(N^2)$ 空間。$B$ は総和のビット数。

## 使用例

~~~cpp
#include "daily/algorithm/SelectedSubarraySumBitAnd.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=selected_subarray_sum_bit_and({1,2,3},2); assert(q.mask==4 && q.intervals.size()==2);
}
~~~

## 成立する理由

指定ビットがすべて立つ区間和が $K$ 個以上あれば、そのビットを残せる。この判定で上位ビットから順に確定する。最後に残った区間から $K$ 個を取れば最大 AND の証人となる。

**関連問題：** [DWACON5th予選B](https://atcoder.jp/contests/dwacon5th-prelims/tasks/dwacon5th_prelims_b)
