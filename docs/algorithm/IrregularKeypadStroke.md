---
title: 穴のあるキーパッドで方向列の各行末に指すキーを読む
documentation_of: ../../daily/algorithm/IrregularKeypadStroke.hpp
---

文字キーと空所を持つ盤、始点、方向列のリストに対し、上下左右の移動を順に行い、各列の終了時の文字を求める。盤外または空所へ向かう一歩は無視する。

## API

`irregular_keypad_stroke(board,start,lines)`。空所は空白、命令はUDLR。空のストロークも現在キーを読む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IrregularKeypadStroke.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=irregular_keypad_stroke({"123","456","789"},{1,1},{"ULL","RRDDD"}); assert(v.keys=="19");
}
~~~
{% endraw %}

## 正当性

各一歩は現在セルと方向だけで移動先が決まるので、初期位置から順に有効な隣接だけを辿れば、行末で返すキーは問題の指位置と一致する。

## 計算量・制約

盤の形状確認 $O(H)$、以後は全命令長と行数の和に線形。
