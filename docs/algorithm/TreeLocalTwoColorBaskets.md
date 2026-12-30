---
title: 各群の二値個数を K 個ずつの同値または同一群に分ける最大組数
documentation_of: ../../daily/algorithm/TreeLocalTwoColorBaskets.hpp
---

群ごとの二値要素数と整数 K が与えられる。K 個を1組として、すべて同じ値なら異なる群から選んでもよく、二値を含む組は同じ群のみから選ぶ。作れる組数を最大化する。

## API

`eez::daily::tree_local_two_color_baskets(stock,k)`

満杯にできる籠の最大数を int64_t で返す。余りは捨ててよい。 各産地の在庫は非負 int、$K$ は正の int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NK)$ 時間、$O(K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TreeLocalTwoColorBaskets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(tree_local_two_color_baskets({ {2,1},{0,2} },3)==1);
}
~~~

## 成立する理由

同じ産地の混色籠をまとめて詰め直せば、単色籠と高々一つの混色籠にできる。混色に使った赤の個数を $K$ で割った余りを DP し、残りは各色ごと純色で詰める。各産地で使える赤の数は一つの区間なので、遷移は円環上の区間存在判定になる。

**関連問題：** [CF1348E](https://codeforces.com/contest/1348/problem/E)
