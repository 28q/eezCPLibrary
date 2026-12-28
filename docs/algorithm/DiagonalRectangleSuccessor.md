---
title: 対角線長と高さの順で横長整数長方形の直後を求める
documentation_of: ../../daily/algorithm/DiagonalRectangleSuccessor.hpp
---

正整数の高さと幅を持つ横長長方形を、対角線長、同長なら高さの昇順で並べる。入力長方形の直後の寸法を求める。

## API

`diagonal_rectangle_successor(h,w)`。1 ≤ h < w ≤ 100万。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiagonalRectangleSuccessor.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=diagonal_rectangle_successor(1,8);assert(z.first==4&&z.second==7);
}
~~~
{% endraw %}

## 正当性

長方形 (h,w+1) は必ず後にあるためその対角線長が探索上限。各高さxごとに、入力より大きい最小幅を二分探索し、得られた候補の最小キーを採る。平方長を整数で比べるので同長を誤らない。

## 計算量・制約

時間 $O(W\log W)$、空間 $O(1)$。
