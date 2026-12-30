---
title: 匿名トークンの同時移動と衝突・逆走禁止による指定時刻配置変換
documentation_of: ../../daily/algorithm/AnonymousDeadlineRouting.hpp
---

## 問題


無向グラフの0/1占有配置 $P,Q$ が与えられる。各時刻に各トークンが待機または一辺移動し、同一頂点への同時到達と同一辺の逆向き同時使用を禁止するとき、指定時刻に $Q$ を作れるか求める。 可否と時刻別の有向辺移動列。

## API

`anonymous_deadline_routing(p,q,edges,rounds,max_cells=100000)` は可否・各ラウンドの有向移動一覧を返す。

駒は区別しない。同時に移動先を空けることは可能。辺は異なる2頂点の組。動かない駒は出力を省く。時間層数または層数×頂点数が max_cells を超えると length_error。ラベルごとの行先指定には使えない。

## 計算量

$V'=O((T+1)N+1)$、$E'=O((T+1)N+TM)$ は時間展開後の頂点・辺数。 時間 $O(V'^2 E')$、領域 $O(V'+E')$。

## なぜ正しいか

時刻ごとに頂点を複製し、頂点を通る容量を1にしたフローを作る。有効な動きは整数流になる。逆向きに同じ辺を使う2駒が見つかったら、その2駒を共に待機させても次の匿名配置は同じ。従って逆走を除いた実行手順を取り出せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AnonymousDeadlineRouting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,0}, q{0,0,1};
    std::vector<std::pair<int,int>> e{ {0,1},{1,2}};
    auto s=anonymous_deadline_routing(p,q,e,2);assert(s && s->size()==2);
}
~~~
{% endraw %}
