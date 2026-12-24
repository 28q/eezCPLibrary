---
title: 同じ長方形スタンプで二値盤面を埋める
documentation_of: ../../daily/algorithm/RectangleStampCoverage.hpp
---

二値盤面 $P,Q$ と正整数 $a,b$ に対し、盤内の $a\times b$ 長方形に $1$ を上書きして $P$ を $Q$ にできるかを判定する。重なりは許すが、消去・回転はしない。

## API

`rectangle_stamp_coverage(p,q,a,b)`（名前空間 `eez::daily::board`）

`optional<vector<Cell>>`。可能なら押す左上座標、不能なら `nullopt`。操作列は最小とは限らず、既に一致なら空。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangleStampCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p = rectangle_stamp_coverage({"100","000"},{"111","011"},2,2);
    assert(p && p->size()==1 && p->front().c==1);
}
~~~
{% endraw %}

## 判定の根拠

$P$ の $1$ が $Q$ の $0$ になることはない。$Q$ の $1$ のみに重なる合法スタンプをすべて使っても悪化しないため、必要な各セルが少なくとも一枚で覆われることが必要十分。目標の空白数、合法な左上位置数の二次元累積和を使う。

## 計算量と契約

時間・空間 $O(HW)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
