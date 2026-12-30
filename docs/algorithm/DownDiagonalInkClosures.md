---
title: 選択セルを下・右下方向に閉包する二値行列の個数
documentation_of: ../../daily/algorithm/DownDiagonalInkClosures.hpp
---

既に黒いマスを保って任意の床を塗り足す。全ての黒マスの直下・右下も（存在すれば）黒となる完成盤の個数を求める。

## API

`down_diagonal_ink_closures(black,mod)`。既存黒は1。空盤の完成は一通り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DownDiagonalInkClosures.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(down_diagonal_ink_closures({"10","00"},97)==2);
}
~~~
{% endraw %}

## 正当性

各列の黒は接尾区間になる。その最上行を x（全部白なら H）とすると、右列の最上行 y は y≤x+1 を満たす必要があり、逆にこの条件で右下閉包は十分。既知黒を含める上限も課し、前列 DP の接尾和で数える。

## 計算量・制約

時間 $O(HW+H+W)$、空間 $O(H)$。
