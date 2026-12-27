---
title: 端駅を一斉に廃止する各駅の消滅ラウンド
documentation_of: ../../daily/algorithm/SynchronousLeafClosureRounds.hpp
---

## 問題

木の次数が 1 以下の駅をラウンドごとに同時に除く。各駅が消える回と、指定回数後の残存駅数を求める。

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
