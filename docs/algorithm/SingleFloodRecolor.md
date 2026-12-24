---
title: 同色連結成分を一度だけ塗り替える
documentation_of: ../../daily/algorithm/SingleFloodRecolor.hpp
---

整数盤面 $P,Q$ に対し、一つのセルを選び、同色の上下左右連結成分全体を一色で塗り替える。高々一回で $P$ を $Q$ にできるかを求める。

## API

`single_flood_recolor(p,q)`（名前空間 `eez::daily::board`）

`optional<vector<FloodStroke>>`。一致なら空、ちょうど一手なら `{seed,color}` 一件、不能なら `nullopt`。色には負数も使用可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleFloodRecolor.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = single_flood_recolor({{4,4},{9,4}},{{0,0},{9,0}});
    assert(plan && plan->size()==1 && plan->front().color==0);
}
~~~
{% endraw %}

## 判定の根拠

任意の不一致セルを種にすると、変えるべき元の成分と新しい色は決まる。その成分のすべてのセルが新色を要求し、全不一致セル数が成分サイズに一致することが必要十分。

## 計算量と契約

時間・空間 $O(HW)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
