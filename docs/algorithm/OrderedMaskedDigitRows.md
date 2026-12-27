---
title: 空欄数字を埋めて固定幅の整数列を狭義増加にする方法を数える
documentation_of: ../../daily/algorithm/OrderedMaskedDigitRows.hpp
---

同じ桁数の整数を表す数字列が複数与えられる。各 ? を独立に数字で埋めて、整数列全体が狭義増加となる割当て数を求める。

## API

`eez::daily::ordered_masked_digit_rows(rows,radix=10)`

法 998244353 での個数。先頭零も固定幅の数字として扱う。 基数2から10。行幅はすべて同じ。空列には1通り。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 行数 $N$、桁数 $L$、基数 $B$ として $O(LBN^3+N^2)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedMaskedDigitRows.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(ordered_masked_digit_rows({"?","?"},3)==3);
}
~~~

## 成立する理由

同じ接頭辞を持つ行区間は連続する。次の桁が d になる先頭部分区間を選び、その内部の大小は後続桁へ、残りは d より大きい桁へ任せて積を取る。全桁が尽きた同値群は高々1行だけ許す。

**関連問題：** [ABC292G](https://atcoder.jp/contests/abc292/tasks/abc292_g)
