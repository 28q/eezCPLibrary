---
title: 現在点より額面が大きい報酬だけを取得して、最終得点を最大にする
documentation_of: ../../daily/algorithm/RunningRewardThresholds.hpp
---

0点から始め、未使用の報酬 $x$ が現在の得点より真に大きい場合だけ取得して $x$ 点を加えられる。取得順は選べる。 到達できる最終得点の最大値を返す。

## API

`running_reward_thresholds(values)` は非負32ビット値100万以下を受ける。0と重複は結果を変えない。

~~~cpp
#include "daily/algorithm/RunningRewardThresholds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(running_reward_thresholds({1,6,4,3,2})==11);
}
~~~

## 正当性と計算量

合法手順の額面は狭義昇順なので、異なる値を昇順に処理する。今まで到達できた点 $s<x$ だけを $s+x$ に移してビット集合に追加する。最高額面を $V$ とすると終点は常に $2V$ 未満。入力同値を何度も使う必要はない。

異なる正値 $D$、最大値 $V$ に対して時間 $O(N\log N+D\lceil V/64\rceil)$、空間 $O(N+\lceil V/64\rceil)$。
