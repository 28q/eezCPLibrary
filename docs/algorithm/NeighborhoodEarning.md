---
title: 選んだ値の近傍を全削除する多重集合の最大得点
documentation_of: ../../daily/algorithm/NeighborhoodEarning.hpp
---

整数の個体を一つ選ぶとその値 $x$ の点を得て、他値 $y$ で $0<|y-x|\le R$ の全個体を消す。選んだ個体も消える。 獲得点の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_neighborhood_earnings(values,radius)`。同値の他の個体は消えない。値 0 は使用してよい。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/NeighborhoodEarning.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_neighborhood_earnings(A{2,2,3,3,3,4},1)==9);
}
~~~

## 正当性と計算量

同じ値の個体は一つ採用できればすべて採用して損はない。したがって値ごとの重みを $x$ と頻度の積とした、距離 $R$ 以下の頂点対を同時に選べない問題。整列した値の右端 $j$ を飛ばすか、採用して距離が $R$ より大きい最後の接頭区間の最適値を足すかの 2 択である。

要素数 $N$、値の種類 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
