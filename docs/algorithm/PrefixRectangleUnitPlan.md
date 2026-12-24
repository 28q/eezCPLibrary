---
title: 左上に固定した長方形への単位加減算
documentation_of: ../../daily/algorithm/PrefixRectangleUnitPlan.hpp
---

符号付き 32 bit 整数の盤面 $P,Q$ に対し、左上を原点とする任意の非空長方形の全セルに $+1$ または $-1$ を加え、$P$ を $Q$ にする最小回数を求める。途中のセル値は数学的な整数として扱う。

## API

`prefix_rectangle_unit_plan(p,q)`（名前空間 `eez::daily::board`）

`optional<PrefixRectanglePlan>`。`moves` は最小手数、`runs` の `{bottom,right,signed_count}` は半開領域 $[0,bottom)\times[0,right)$ と正味の回数。形不一致は `nullopt`。真の手数が `uint64_t` に収まらない場合は `overflow_error`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PrefixRectangleUnitPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v = prefix_rectangle_unit_plan({{0,0},{0,0}},{{2,1},{1,1}});
    assert(v && v->moves==2);
}
~~~
{% endraw %}

## 判定の根拠

$D=Q-P$ とし、盤外は $0$ とする。各左上長方形の正味回数は右下からの二次元差分 $D_{i,j}-D_{i+1,j}-D_{i,j+1}+D_{i+1,j+1}$ に一意に決まる。その絶対値合計は下界であり、各長方形に必要な符号の操作だけを行えば達成される。

## 計算量と契約

時間 $O(HW)$、出力を除く追加空間 $O(1)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
