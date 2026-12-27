---
title: 行・列を消して黒マスをちょうど K 個残す方法数
documentation_of: ../../daily/algorithm/RowColumnEraseCount.hpp
---

二値盤から任意の行と列をそれぞれ選んで消す。残った黒マスが $K$ 個になる削除集合の個数を求める。

## API

`row_column_erase_count(P,K,mod=1000000007)`（名前空間 `eez::daily::board`）

各行・列は高々一回削除。同じ残存模様になる別の選択は別解。正の `uint32_t` を法とし、短辺が16を超える未対応入力は `nullopt`（自明な範囲外の $K$ は0）。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowColumnEraseCount.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto x=row_column_erase_count({"1"},0,17); assert(x && *x==3);
}
~~~
{% endraw %}

## 判定の根拠

短辺の残し方をグレイ順で一枚ずつ切り替える。長辺の各線に残る黒数を $c$ とすると、その線の採否は生成関数に $1+x^c$ を掛けることに対応する。$c=0$ でも二択ある。

## 計算量と契約

短辺 $S$、長辺 $L$ について時間 $O(2^S (L+1)(K+1))$、追加領域 $O(L+K)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
