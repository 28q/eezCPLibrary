---
title: 図面の各記号に隣接する横書き数値を一度ずつ対応づける
documentation_of: ../../daily/algorithm/SchematicNumberContacts.hpp
---

数字・空白記号 .・その他の記号からなる盤を与える。各行の最大連続数字列を一つの非負整数と読み、八近傍に各記号がある数値の集合を求める。

## API

`schematic_number_contacts(board)`。数字はASCII。個々の値・出力和のuint64超過を検出。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SchematicNumberContacts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=schematic_number_contacts({"12.","*.3"}); assert(z.sum==12 && z.numbers.size()==2);
}
~~~
{% endraw %}

## 正当性

横方向の連続桁を一度に読んで固有IDを付け、その短冊を囲む一周の矩形を調べる。同一の記号位置はこの数値について一回だけ現れるので、複数桁が接していても同じIDが重複しない。

## 計算量・制約

記号接触数を $K$ として時間 $O(HW+K\log(K+2))$、出力を含む空間 $O(HW)$。
