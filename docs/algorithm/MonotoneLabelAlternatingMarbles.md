---
title: 辺ラベル非減少制約付き二駒交互移動ゲームの勝敗表
documentation_of: ../../daily/algorithm/MonotoneLabelAlternatingMarbles.hpp
---

## 問題

文字ラベル付き DAG に二駒を置き、各手番で自分の駒だけを進める。直前の手のラベル未満を使えず、動けないと負けのときの全初期対の勝敗を求める。

## API

`MonotoneLabelAlternatingMarbles::solve(n, edges)`。`Road{from,to,label}` のラベルは非負整数。戻り値 `[u][v]` は手番の駒が `u`、相手が `v` のとき勝てる直前ラベルの最大値（常に負けなら `-1`）。開始時は `>=0` なら勝ち。DAG 限定。

## 計算量

時間 $O(N^2+NM)$、空間 $O(N^2+M)$。

## なぜ正しいか

前手のラベルが小さいほど手が増えるので、勝てるラベルの集合は初期区間。ラベル $w$ で $u$ から $x$ へ動いて勝てるのは、相手視点 $(v,x)$ の上限が $w$ 未満のとき。両駒のトポロジカル順位の和が必ず増えるので、その和の降順に確定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneLabelAlternatingMarbles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=MonotoneLabelAlternatingMarbles;
    const std::vector<R::Road> e{{0,1,2}};
    auto r=R::solve(2,e);
    assert(r[0][1]==2 && r[1][0]==-1);
}
~~~
{% endraw %}
