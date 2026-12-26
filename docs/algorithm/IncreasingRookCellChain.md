---
title: 同行・同列で値を増やしながら進む最長の列
documentation_of: ../../daily/algorithm/IncreasingRookCellChain.hpp
---

整数行列の任意のセルから始め、同じ行または同じ列の任意のより大きな値へ移れる。訪問するセル数が最大となる経路を一つ求める。

## API

`increasing_rook_cell_chain(g)`。任意の32ビット整数と等値を許す。空なら空列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IncreasingRookCellChain.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=increasing_rook_cell_chain({{3,1},{3,4}});
    assert(p.size()==2);
}
~~~
{% endraw %}

## 正当性

値の小さい順に処理し、各行・列に既に確定した最長経路の終点を保存する。等しい値は移動禁止なので同値グループを一括計算してから更新する。最良の前駆をたどれば最大長の経路を復元できる。

## 計算量・制約

セル数 $N=HW$ に対し時間 $O(N\log N)$、領域 $O(N)$。幅0では形状検査 $O(H)$。
