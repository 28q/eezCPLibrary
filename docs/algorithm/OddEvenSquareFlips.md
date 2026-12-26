---
title: 偶数辺の全正方形の1の個数を奇数にする
documentation_of: ../../daily/algorithm/OddEvenSquareFlips.hpp
---

二値盤の1マスを反転する操作に対し、辺長が偶数のすべての正方部分盤に奇数個の1がある状態にする最小反転数を求める。

## API

`odd_even_square_flips(board)`。空盤や一次元の盤では0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OddEvenSquareFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(odd_even_square_flips({"00","00"})==1);
}
~~~
{% endraw %}

## 正当性

4×4を四つの2×2に分けると各々が奇数なら全体は偶数なので、縦横とも4以上なら不可能。短辺が3以下なら2×2だけを調べ、短辺の各列マスクを状態とした DP で編集距離を最小化する。

## 計算量・制約

$a=\min(H,W)\le3$ なら時間 $O(HW+\max(H,W)\,a4^a)$、追加空間 $O(2^a)$。長方形の入力検査に $O(HW)$。
