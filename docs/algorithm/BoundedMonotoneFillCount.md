---
title: 点ごとの許容範囲で非減少列の補完数を求める
documentation_of: ../../daily/algorithm/BoundedMonotoneFillCount.hpp
---

各位置に許された整数の閉区間が与えられる。各位置から一つずつ選んで作る非減少列を数える。

## API

`eez::daily::bounded_monotone_fill_count(bands, mod)`

異なる完成列の個数を指定正整数で割った余り。 逆順の許容域または非正の法は `invalid_argument`。時間と記憶量のため全域幅 $R\le10^6$ を要し、超過は `length_error`。空列は一通り。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(NR)$、領域 $O(R)$。

## 使用例

~~~cpp
#include "daily/algorithm/BoundedMonotoneFillCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(bounded_monotone_fill_count({ {1,2},{1,2},{2,3} },100)==6);
}
~~~

## 成立する理由

最後に選んだ値が $v$ の接頭辞の個数は、その時点で $v$ が許可されていれば、直前の値が $v$ 以下である状態数の和になる。値に沿った累積和で一時刻の遷移全体を線形にできる。

**関連問題：** [ABC222D](https://atcoder.jp/contests/abc222/tasks/abc222_d)
