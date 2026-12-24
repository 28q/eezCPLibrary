---
title: 行・列を単色で上書きする
documentation_of: ../../daily/algorithm/LineOverwriteRecovery.hpp
---

空白盤面から、一行全体または一列全体を正の一色で上書きする。非負整数の目標盤面 $Q$ を作れるかを判定し、塗る順番を求める。$0$ は空白。

## API

`line_overwrite_recovery(q)`（名前空間 `eez::daily::board`）

`optional<vector<LineStroke>>`。`{row,index,color}` の `row=true` は行、`false` は列。各線は高々一度出力し、最短性は保証しない。不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LineOverwriteRecovery.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = line_overwrite_recovery({{1,2},{1,1}});
    assert(plan && !plan->empty());
}
~~~
{% endraw %}

## 判定の根拠

同じ線を複数回塗っても、最後より前の塗りは捨てられる。逆向きに見ると、その線上の未処理セルが正の単色なら最後に塗ってよい。この除去で他の線の異なる色数は増えない。消せる線が尽きても未処理の正の色が残れば、最後の一手がないため不可能。

## 計算量と契約

$L=\max(H,W)$ として $L\ge2$ で時間 $O(HW\log L)$、空間 $O(HW)$。長さ $0,1$ の線も扱う。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
