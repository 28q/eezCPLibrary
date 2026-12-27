---
title: 隣同士の高低差を1以内に抑える最少かさ上げ
documentation_of: ../../daily/algorithm/LipschitzRaiseClosure.hpp
---

高さの整数盤に対し、マスを1ずつ高くする操作のみで、隣接する全ての高さの差を高々1にする。最少操作数と最終盤を求める。

## API

`lipschitz_raise_closure(heights)`。負の初期高度も許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LipschitzRaiseClosure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=lipschitz_raise_closure({{3,0,0}}); assert(p.added==3 && p.heights[0][2]==1);
}
~~~
{% endraw %}

## 正当性

各地点の最終高度はどの出発点の初期高度からも両点の距離を引いた値以上。これらの最大値自身が隣接差制約を満たす。各行で左右、各列で上下の最大値を伝播させるとこのマンハッタン包絡を正確に計算できる。

## 計算量・制約

時間 $O(HW)$、出力を除く追加空間 $O(1)$。
