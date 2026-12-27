---
title: 行・列を反転して単色にできる最大長方形を求める
documentation_of: ../../daily/algorithm/LineFlipUniformRectangle.hpp
---

0/1盤の任意の行・列を反転できる。反転後にすべて0となる軸平行部分長方形の最大面積と、そのための反転を求める。

## API

`line_flip_uniform_rectangle(board)`。長方形外の値は不問。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LineFlipUniformRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits a; a.emplace_back("01"); a.emplace_back("10");
    auto p=line_flip_uniform_rectangle(a); assert(p.height*p.width==4);
    for (int r=0;r<2;++r) for (int c=0;c<2;++c)
        assert((a[r][c]-'0')==((p.row_flip[r]-'0')^(p.col_flip[c]-'0')));
}
~~~
{% endraw %}

## 正当性

内部の各2×2の四隅XORが0であることが、全セルを行と列のXORの形で表せる必要十分条件。行ごとに連続する良い2×2の高さを蓄積し、単調スタックでその水平の最大区間を求める。高さ・幅に1ずつ戻した元盤面の面積で比較し、一行・一列も別に含める。

## 計算量・制約

時間 $O(HW)$、補助空間 $O(H+W)$。
