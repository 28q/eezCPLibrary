---
title: 全ての行列が同じ枚数のドミノに触れる配置を構成する
documentation_of: ../../daily/algorithm/EqualLineDominoTouches.hpp
---

正方盤に重ならないドミノを1枚以上置く。各行・各列に少なくとも1マスが含まれるドミノの枚数を全て等しくする配置を一つ求める。

## API

`equal_line_domino_touches(n)`。N は正。行内の横ドミノは二マスあっても1枚と数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualLineDominoTouches.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=equal_line_domino_touches(7); assert(a && a->size()==14);
}
~~~
{% endraw %}

## 正当性

横枚数 u・縦枚数 v、各線の品質 k とすると u+2v=2u+v=Nk。よって u=v、かつ Nk は3の倍数。1・2角では不可能。3角は品質1の二枚構成。それ以上は4角の対角ブロックと末尾4〜7角のブロックに分け、全て品質3の具体的な小配置を使う。異なる対角ブロックは行列を共有しない。

## 計算量・制約

時間・出力空間 $O(N)$。
