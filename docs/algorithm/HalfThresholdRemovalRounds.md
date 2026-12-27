---
title: 個別に先取りして最大値の半分超を消すラウンド数を減らす
documentation_of: ../../daily/algorithm/HalfThresholdRemovalRounds.hpp
---

正の高さの列からまず高々 $K$ 本を個別に抜く。次に残存最大高 $H$ の半分より高いものを一括で抜く。ラウンド数を最小にし、その範囲で個別除去数も最小にする。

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
