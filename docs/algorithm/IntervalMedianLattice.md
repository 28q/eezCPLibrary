---
title: 区間ごとに整数を選んだときの中央値の全範囲を求める
documentation_of: ../../daily/algorithm/IntervalMedianLattice.hpp
---

各位置で固有の閉区間内から整数を一つずつ選ぶ。中央値として取り得る最小値・最大値・異なる値の個数を求める。

## API

`eez::daily::interval_median_lattice(intervals)`

中央値を 2 倍した整数で返す。偶数長では中央二値の平均を用いる。 空列、逆順区間は invalid_argument。結果の first2 と last2 は両端、step2 は隣接値の差、count は格子点数。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalMedianLattice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=interval_median_lattice({ {1,2},{2,5} }); assert(q.first2==3 && q.last2==7 && q.count==5);
}
~~~

## 成立する理由

すべて下端を選べば最小、上端を選べば最大。1 座標ずつ 1 増やすと順序統計は単調で、奇数長の中央は高々 1、偶数長の中央二項の和も高々 1 しか変わらない。従って途中に欠ける格子点はない。

**関連問題：** [ABC169E](https://atcoder.jp/contests/abc169/tasks/abc169_e)
