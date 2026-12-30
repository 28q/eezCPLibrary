---
title: 一点のラベルを隣接全頂点にコピーする反復更新
documentation_of: ../../daily/algorithm/NeighborBroadcastLabelHistory.hpp
---

## 問題

無向道路網の各駅が表示値を持つ。指定駅の現在値を全ての隣駅に同時にコピーする命令を順に処理し、最終表示と各転送値を求める。

## API

`neighbor_broadcast_label_history(initial,roads,sources)`。値は符号付き 64 bit。自己辺・並行辺があっても単一の同時転送として扱う。

## 計算量

$B=\lceil\sqrt{2M+1}\rceil$。時間 $O((N+M)\log(N+M)+(Q+N)B)$、空間 $O(N+M+Q)$。

## なぜ正しいか

次数が $B$ 未満の発信局は隣駅に直接書き込み、それ以外では発信時刻と値だけを記録する。読み出し時に、自駅への直接書き込みと隣接する大次数局の最新発信を比べる。大次数局は $2M/B$ 以下なので、最新値を読み出すために全道路を見る必要はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NeighborBroadcastLabelHistory.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=neighbor_broadcast_label_history({5,6,7},{{0,1},{1,2}},{0,1});
    assert((q.transmitted==std::vector<std::int64_t>{5,5}) && q.final[2]==5);
}
~~~
{% endraw %}
