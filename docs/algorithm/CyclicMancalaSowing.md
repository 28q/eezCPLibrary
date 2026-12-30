---
title: 指定項を0にし元の値を右隣から円環順に単位加算する列更新
documentation_of: ../../daily/algorithm/CyclicMancalaSowing.hpp
---

非負整数列を円環上に並べる。指定項を0にし、元の値の回数だけ右隣から順に各項へ1を加える。指定更新列を適用した後の値を求める。

## API

`eez::daily::cyclic_mancala_sowing(stones,moves)`

各山の最終個数。何周しても一周ずつは処理しない。 石は非負、山番号は0始まり。空の盤と空の操作は許し、盤外の指示は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicMancalaSowing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=cyclic_mancala_sowing({0,5,0},{1}); assert((p==std::vector<std::int64_t>{2,1,2}));
}
~~~

## 成立する理由

$s$ 個を配ると各山が $\lfloor s/N\rfloor$ 個ずつ受け取り、余りは右から連続する区間に一個ずつ入る。取り出しと巡回加算を差分の Fenwick 木で管理する。

**関連問題：** [ABC340E](https://atcoder.jp/contests/abc340/tasks/abc340_e)
