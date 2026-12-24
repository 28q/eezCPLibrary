---
title: 固定サイズの長方形を反転する
documentation_of: ../../daily/algorithm/FixedRectangleBitBrush.hpp
---

二値盤面 $P,Q$ と正整数 $a,b$ に対し、盤内の $a\times b$ 長方形の全マスを同時に反転して $P$ を $Q$ にする最小手数と操作列を求める。上下左右はつながらない。

## API

`fixed_rectangle_bit_brush(p,q,a,b)`（名前空間 `eez::daily::board`）

`optional<vector<Cell>>`。各 `{r,c}` は反転長方形の左上。長さが最小手数。盤面の形が不一致または到達不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FixedRectangleBitBrush.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = fixed_rectangle_bit_brush({"000","000"},{"011","011"},2,2);
    assert(plan && plan->size()==1 && plan->front().c==1);
}
~~~
{% endraw %}

## 判定の根拠

左上から走査すると、まだ決めていない長方形のうち現在マスを変更できるのは、このマスを左上とするものだけである。反転が必要なら一度使い、はみ出すなら不可能。二回の使用は消せるため、求まった奇数回使用の集合が最短。二次元差分で使用中の長方形の偶奇を追う。

## 計算量と契約

時間 $O(HW)$、空間 $O(HW)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
