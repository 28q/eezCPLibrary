---
title: 各片が1セル以上を含む二値盤の K 片への上・左逐次切断順数
documentation_of: ../../daily/algorithm/OrderedAppleCutCount.hpp
---

りんごのあるセルを 1 で表す。毎回、手元の長方形から上側または左側を切って渡し、右下を含む側を残す。最終的な $K$ 片すべてにりんごが一個以上ある切断順の数を求める。

## API

`ordered_apple_cut_count(p,pieces,mod)`（名前空間 `eez::daily::board`）

正の `uint32_t` の法で返す。手順順序を区別し、最後の一片も有効でなければならない。剰余が零でも実際の解がないとは限らない。空盤面は零。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedAppleCutCount.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    assert(ordered_apple_cut_count({"11","11"},2,1000)==2);
}
~~~
{% endraw %}

## 判定の根拠

状態は現在の右下部分行列の左上と残りの片数。横に切れる境界は、その部分行列の最初のりんご行より下の全境界、縦も同様。残り片数が一つ小さい DP の縦・横累積和を作ると、各向きの遷移和を定数時間で得られる。

## 計算量と契約

時間 $O(KHW)$、追加空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
