---
title: 行・列の並べ替えで二本の対角線だけに印を集める
documentation_of: ../../daily/algorithm/CrossDiagonalSwapLayout.hpp
---

奇数次の二値正方形行列の行と列を自由に交換できる。主対角線と反対対角線上のセルだけが1となる配置にできるか判定し、可能なら行と列の順序を返す。

## API

`cross_diagonal_swap_layout(bits)`。奇数次のみ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CrossDiagonalSwapLayout.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("001"); b.emplace_back("110"); b.emplace_back("110");
    auto z=cross_diagonal_swap_layout(b); assert(z && z->rows[1]==0 && z->cols[1]==2);
}
~~~
{% endraw %}

## 正当性

X字盤の行・列の二部関係は中央の単独辺一つと、それ以外の互いに素な完全二部2対2からなる。逆に各2対2を上下・左右の対称位置に配置すればよい。

## 計算量・制約

時間 $O(N^2)$、追加空間 $O(N)$。
