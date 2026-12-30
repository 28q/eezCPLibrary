---
title: 各セルの八近傍零個数が閾値以上となる反復削除時刻
documentation_of: ../../daily/algorithm/SandcastleWaveTimes.hpp
---

各マスが更地または強度付きの砂である。波ごとに八近傍の更地数が強度以上の砂が同時に崩れる。各マスが崩れる波の番号と最終崩壊波を求める。

## API

`sandcastle_wave_times(board)`。更地.、強度1〜9。盤外は近傍に数えない（公式設定は外周全て更地）。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SandcastleWaveTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [t,g]=sandcastle_wave_times({".11"}); assert(t==2 && g[0][2]==2);
}
~~~
{% endraw %}

## 正当性

各更地をその崩壊時刻順に一度だけ処理し、隣の未崩壊セルの残り強度を減らす。初めて0に達する時刻ではその時刻までの更地により次の波で崩れる。

## 計算量・制約

時間・空間 $O(HW)$。
