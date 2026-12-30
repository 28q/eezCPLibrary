---
title: 上端・左端から最初の白セルまでの二値セル一括変更と残存個数
documentation_of: ../../daily/algorithm/BorderRayReversi.hpp
---

正方盤の内側を黒、右辺・下辺を白にして開始する。上辺から下へ、または左辺から右へ最初の白石まで黒石を白くする操作を繰り返し、残る黒石数を求める。

## API

`BorderRayReversi(n)`、`down(column)`、`right(row)`、`remaining()`。引数は0始まりの内側の行列番号。重複操作も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BorderRayReversi.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    BorderRayReversi b(5); assert(b.down(2)==6 && b.right(2)==5 && b.down(2)==5);
}
~~~
{% endraw %}

## 正当性

各行の最左の白石と各列の最上の白石を管理する。白化した線分は、反対軸の接頭区間に対する上限更新になる。区間の上限を線分木に保持し、1点の実値は葉までの最小で得る。

## 計算量・制約

構築・空間 $O(N)$、更新 $O(\log N)$、個数取得 $O(1)$。
