---
title: 色別一度の長方形上書きによる目標行列の構成
documentation_of: ../../daily/algorithm/MonochromeLayerPrinter.hpp
---

空白盤面と非負整数の目標盤面 $Q$ に対し、正の各色を高々一度、単色の長方形として重ね塗りして $Q$ を作れるかを判定する。$0$ は塗れない空白。

## API

`monochrome_layer_printer(q)`（名前空間 `eez::daily::board`）

`optional<vector<LayerStroke>>`。色と半開長方形 `{color,top,left,bottom,right}` を描画順に返す。不能なら `nullopt`。使う色は目標に現れるものだけ。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromeLayerPrinter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = monochrome_layer_printer({{1,1,1},{1,2,1},{1,1,1}});
    assert(plan && plan->size()==2 && plan->back().color==2);
}
~~~
{% endraw %}

## 判定の根拠

色 $x$ の見える全セルを囲む最小長方形は必ず一度塗られる。その中の別色 $y$ は $x$ より後でなければならない。空白を含む長方形、またはこの先行関係の閉路があれば不可能。なければトポロジカル順に最小長方形を塗ると各セルに最後に正しい色が残る。

## 計算量と契約

$C$ を色数、$S$ を各最小長方形の面積の和、$E$ を異なる先行関係数とする。$C\ge2$ なら時間 $O((HW+S)\log C)$、$C<2$ なら $O(HW)$。追加空間 $O(C+E)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。

対応問題：[LeetCode 1591: Strange Printer II](https://leetcode.com/problems/strange-printer-ii/description/)。
