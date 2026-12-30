---
title: 二多重集合間の要素交換による一致の最小費用
documentation_of: ../../daily/algorithm/BasketMinimumExchange.hpp
---

非負整数の 2 袋から 1 個ずつ選び交換する。コストは交換する 2 値の小さい方である。 両袋の多重集合を一致させる最小コストを求める。

## API

名前空間は `eez::daily`。`minimum_basket_exchange_cost(a,b)`。長さ不一致または達成不能なら `nullopt`。値 0 の品も通常通り使える。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BasketMinimumExchange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_basket_exchange_cost(A{1,4,4},A{1,7,7})==2);
}
~~~

## 正当性と計算量

各値の合計個数が偶数なら、各袋が送り出す余剰は確定する。両側の余剰を合わせ $2t$ 個とする。直接交換は小さい側で支払い、全体の最小値 $m$ を経由すればどの組も $2m$ で交換できる。安い側 $t$ 個と高い側 $t$ 個を分け、互いに異なる袋同士を組める（両袋の余剰は各 $t$ 個）。これで安い側それぞれの $\min(x,2m)$ の和を達成。下界を示すため、交換列を品に名前を付けて追う。移動が必要な $2t$ 品をカバーする交換のうち、双方とも初めてカバーする回は最大 $t$ 組で、両者中の安い値を払う。一方だけを初めてカバーする回は $m$ 以上。2 品同時にカバーした $s$ 回が使った小さい値は相異なる $s$ 品の値であり、残り $2t-2s$ 品には $m$ ずつかかる。従って最安 $t$ 個の各値を $2m$ で打ち切った和を下回れない。

片方の要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
