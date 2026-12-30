---
title: 高々 K 点の事前削除後に最大値の半分を超える項を一斉削除する最小回数
documentation_of: ../../daily/algorithm/HalfThresholdRemovalRounds.hpp
---

正整数列からまず高々 K 個を個別に削除する。次に残存最大値 H の半分より大きい項を一斉に削除する操作を空列になるまで繰り返す。一斉削除回数を最小化し、同率なら事前削除数を最小化する。

## API

`eez::daily::half_threshold_removal_rounds(heights,k)`

{ラウンド数,個別除去数} の辞書式最小値を返す。 $0\le K\le N$、高さは正 int。空列の結果は {0,0}。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 最大高を $H$ として $O(N\log N+N\log H)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/HalfThresholdRemovalRounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=half_threshold_removal_rounds({1,2,8},1); assert(q.rounds==2 && q.individual==1);
}
~~~

## 成立する理由

昇順にすると最大を個別に消すか、それを残して一回で半分超をまとめて消すかの二択。使えるラウンド数ごとに必要な個別除去数を求める。先取り無しでも毎回残存最大が半分以下になる。

**関連問題：** [ABC203F](https://atcoder.jp/contests/abc203/tasks/abc203_f)
