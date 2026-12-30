---
title: 一様重みのクリーク集合の和グラフの最小全域木
documentation_of: ../../daily/algorithm/PricedCliqueRoadGroupPurchases.hpp
---

## 問題

各グループ内の任意の二駅を固定単価で結べるとき、全駅を連結する最小敷設費と購入辺を、各グループの完全グラフを展開せず求める。

## API

`priced_clique_road_group_purchases(n,offers)`。`CliqueRoadOffer` の `members` は駅番号列、`price` は非負 32 bit 単価。空・重複のあるグループも許す。購入辺は `(駅, 駅, 元のグループ番号)`。$N\ge1$。

## 計算量

全会員数を $L$、グループ数を $G$ として時間 $O(G\log G+(N+L)\alpha(N))$、入力を除く空間 $O(N+G)$。

## なぜ正しいか

単価が小さい順にグループを処理する。同一価格のクリークは、内部の異なる連結成分全てをその価格でつなげる。任意の会員を中心とする星で同じ成分の合併と費用が実現するので、全辺を列挙した Kruskal 法と同じ最小費用になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PricedCliqueRoadGroupPurchases.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=priced_clique_road_group_purchases(3,{{{0,1,2},7},{{0,2},2}});
    assert(r && r->cost==9 && r->edges.size()==2);
}
~~~
{% endraw %}
