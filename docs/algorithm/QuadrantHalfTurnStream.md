---
title: 縦横の切れ目で四分した各領域の半回転を一括適用する
documentation_of: ../../daily/algorithm/QuadrantHalfTurnStream.hpp
---

各命令で指定行境界・列境界により盤を四分し、四つの領域をそれぞれ180度回す。命令列をすべて実行した後の盤を求める。

## API

`quadrant_half_turn_stream(board,cuts)`。各Cellは上側行数・左側列数。端の切れ目も許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/QuadrantHalfTurnStream.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::string> b; b.emplace_back("abc"); b.emplace_back("def");
    auto a=quadrant_half_turn_stream(b,{{1,1}}); assert(a[0]=="acb" && a[1]=="dfe");
}
~~~
{% endraw %}

## 正当性

高さHの盤を上a行と残りで反転すると、行番号rはどちら側でも a−1−r (mod H) へ移る。列も同様。各軸の写像を符号とずれだけで更新し、全命令の後に各セルを一度だけ移す。

## 計算量・制約

時間 $O(Q+HW)$、出力外の空間 $O(1)$。
