---
title: 二色の連結成分条件を満たす極大長方形を列挙する
documentation_of: ../../daily/algorithm/MaximalTwoColorPatches.hpp
---

文字盤の長方形で、ちょうど二色が現れ、一色が1連結成分、他色が2成分以上であるものを考える。他のそのような長方形に含まれないものをすべて求める。

## API

`maximal_two_color_patches(board)` は `{top,left,bottom,right}` の配列を返す。下端・右端を含まない。英字以外も使用可。各辺20以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaximalTwoColorPatches.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(maximal_two_color_patches({"ABA"}).size()==1);
}
~~~
{% endraw %}

## 正当性

各長方形を独立に洪水探索し条件を判定する。大きい長方形から順に、有効な上位長方形が存在するという印を各辺を1縮めた子へ伝播する。印を受けなかった有効長方形だけが極大である。

## 計算量・制約

時間 $O(H^3 W^3)$、空間 $O(H^2W^2)$。
