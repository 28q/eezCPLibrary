---
title: 二つの二値行列の平行移動・論理和による目標行列の構成
documentation_of: ../../daily/algorithm/TwoSheetOverlay.hpp
---

二枚の二値シートと目標盤面に対し、それぞれのシートを一度ずつ平行移動し、1 の和集合が目標の 1 に厳密に一致する配置を求める。回転・切り取りは不可。

## API

`two_sheet_overlay(a,b,q)`（名前空間 `eez::daily::board`）

`optional<SheetOverlay>`。`first_offset,second_offset` を元の各セル座標に加える。0 の余白は盤外にはみ出してよいが 1 はすべて盤内。空シートの平行移動は代表 `{0,0}`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoSheetOverlay.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=two_sheet_overlay({"11"},{"1"},{"111"});
    assert(p.has_value());
}
~~~
{% endraw %}

## 判定の根拠

各シートから一つの 1 を固定すると、その移動先は目標の 1 のどれか。よって全候補を列挙し、シートの全 1 が目標内に収まるものだけを残せる。二つの合法候補を重ねた相異なる 1 の個数が目標の個数に等しければ被覆が完全。

## 計算量と契約

両シートと目標のセル数合計を $G$、1 の数を $A,B,T$、合法候補数を $U,V$ とする。時間 $O(G+T(A+B)+UA+UV(B+1))$、空間 $O(G+U+V)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
