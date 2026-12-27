---
title: ディーラーの停止条件とバースト上限から最適停止方針を求める
documentation_of: ../../daily/algorithm/ThresholdDealerStoppingPolicy.hpp
---

公平な $D$ 面サイコロの目を加えるゲームで、ディーラーは $L$ 点以上で停止する。自分は $N$ 点超過で負け、そうでなければ相手の超過または自分の厳密な高得点で勝つ。各点数での最大勝率と停止・続行を求める。

## API

`eez::daily::threshold_dealer_stopping_policy(n,l,d)`

win[s] は自分が s 点での勝率、stop[s] は停止を選んでよいか。 $1\le L\le N$、$D\ge1$。出目は 1 から $D$。同点は負け。浮動小数点計算なので同一勝率の境界では微差があり得る。

**計算量：** $O(N+L+D)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThresholdDealerStoppingPolicy.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=threshold_dealer_stopping_policy(3,2,2); assert(q.win[0]>0.46874L && q.win[0]<0.46876L);
}
~~~

## 成立する理由

ディーラーは一度通った合計には戻らない。到達確率を直近 $D$ 個の未停止状態の和で順算する。自分については停止した場合の勝率と、次の $D$ 得点の最適値の平均を後ろから比較する。

**関連問題：** [ABC342F](https://atcoder.jp/contests/abc342/tasks/abc342_f)
