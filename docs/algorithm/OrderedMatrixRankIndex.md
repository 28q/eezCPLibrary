---
title: 行・列が整列した行列から重複を含む第 K 要素と順位区間を引く
documentation_of: ../../daily/algorithm/OrderedMatrixRankIndex.hpp
---

各行・各列が昇順の整数行列から重複も別に数える第 K 小値と、その値が占める順位の区間を求める。

## API

`OrderedMatrixRankIndex index(board); index.select(k)`。kは1始まり。構築時に整列条件を検査する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedMatrixRankIndex.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    OrderedMatrixRankIndex ix({{1,2},{2,5}}); auto r=ix.select(3); assert(r.value==2 && r.below==1 && r.at_most==3);
}
~~~
{% endraw %}

## 正当性

ある値以下の各行の接頭長は下の行ほど短くなる。右上から階段状に走査すれば総個数を線形時間で求められる。累積個数が K 以上になる最小の値を二分探索する。

## 計算量・制約

構築・保存 $O(HW)$、値幅 $V$ のとき各問い合わせ時間 $O((H+W)\log(V+2))$、追加空間 $O(1)$。
