---
title: 残存指定ラベルのセルを使った行・列全体削除による最大削除面積
documentation_of: ../../daily/algorithm/RedPivotLineErasure.hpp
---

赤または青のマスから始め、残った赤マスを選んでその行全体か列全体を白にできる。最終的な白マス数を最大化する操作列を求める。

## API

`red_pivot_line_erasure(board)`。赤R・青B。`row` がtrueなら支点の行を消す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RedPivotLineErasure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=red_pivot_line_erasure({"RB","BB"}); assert(v.white==2 && v.moves.size()==1);
}
~~~
{% endraw %}

## 正当性

赤マスを行頂点と列頂点を結ぶ辺とみる。一つの連結成分で最後の一頂点は消せず、逆に全域木の葉から消せば他の全頂点を消せる。各成分の最後を行か列かで振り分けると、残った行数と列数の積はその振り分け数に関する凹二次式。最小はいずれかの端点なので、全成分で同じ側を残す二択だけを比較する。

## 計算量・制約

$S=HW$、赤マス数 $E$ として時間 $O(S+H+W)$、空間 $O(H+W+E)$。
