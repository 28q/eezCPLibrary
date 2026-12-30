---
title: 次数1以下の頂点を同時削除する反復の各頂点削除時刻
documentation_of: ../../daily/algorithm/SynchronousLeafClosureRounds.hpp
---

## 問題

木の各反復において残存グラフで次数 1 以下の頂点を全て同時に削除する。各頂点の削除時刻と、指定反復回数後の残存頂点数を求める。 各頂点の削除時刻と、指定回数の反復直後に残る頂点数。

## API

`SynchronousLeafClosureRounds index(parent)`。`index.round[v]` は 1 始まり。`index.remaining(k)` は $k$ ラウンド後の駅数。単独の駅も第 1 回に消える。

## 計算量

構築時間・空間 $O(N)$、1 問い合わせ $O(1)$。

## なぜ正しいか

最初の端駅を全て同じ第 1 回に入れる。現在回の端駅に隣接する道路を外し、新しく次数 1 以下になった駅は次の回に追加する。既に予定済みの駅は繰り返し加えず、同じ回に対する連鎖閉鎖を防ぐ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SynchronousLeafClosureRounds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    SynchronousLeafClosureRounds q({-1,0,1,2,3});
    assert(q.round[2]==3 && q.remaining(1)==3);
}
~~~
{% endraw %}
