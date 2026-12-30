---
title: 木の頂点集合の動的反転と単純路頂点集合の判定
documentation_of: ../../daily/algorithm/ToggleCompleteStationPath.hpp
---

## 問題

木の各駅を有効または無効とする。一駅ずつ反転した後、有効駅の集合が一本の単純路の頂点集合とちょうど一致するかを毎回求める。

## API

`ToggleCompleteStationPath index(parent,bits)`、`index.toggle(v)`、変更せず調べる `index.is_path()`。一点の路線も真、全駅無効は偽。

## 計算量

構築時間・空間 $O(N)$、1 反転・判定は $O(1)$。

## なぜ正しいか

有効駅の誘導森は、親も有効な駅数を辺数として持つ。辺数が頂点数より一少なければ連結である。次数 3 以上の駅を除くには、有効な子が 3 以上の有効駅を禁じ、有効な子が 2 の有効駅は高々一つかつその親が無効でなければならない。連結路において子を二つ持てるのは最上段の駅だけだからである。反転は本人と親の子数分類だけを変える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ToggleCompleteStationPath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    ToggleCompleteStationPath q({-1,0,0,0},{1,1,1,1});
    assert(!q.is_path() && q.toggle(2));
}
~~~
{% endraw %}
