---
title: Kセルを均等に選ぶときの最小外接矩形の期待面積
documentation_of: ../../daily/algorithm/ExpectedMarkedBounds.hpp
---

H×W 個の全セルから相異なる K セルを等確率に選ぶ。選んだセルをすべて含む最小軸平行矩形の期待面積を法 998244353 で求める。

## API

`expected_marked_bounds(h,w,k)`。1≤K≤HW<998244353。K=1 は常に1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExpectedMarkedBounds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(expected_marked_bounds(2,2,4)==4);
}
~~~
{% endraw %}

## 正当性

各候補矩形がちょうど外接矩形になるには上下左右の各辺に少なくとも1個の選択点が必要。空の辺を包除して場合の数を求め、面積と配置数を掛ける。全組合せ数で割れば期待値になる。1行・1列で重なった辺を除く際は残余辺長を0未満にしない。

## 計算量・制約

法を $p$ として時間 $O(HW+\log p)$、領域 $O(HW)$。
