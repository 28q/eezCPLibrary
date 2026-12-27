---
title: 前方の各数を連結した値の総和を終点別に求める
documentation_of: ../../daily/algorithm/OrderedNumeralConcatenationTotals.hpp
---

基数 $B$ において、各位置 $j$ より前の各整数を $a_j$ の前に並べた数を作る。これらの総和を $j$ ごとに求める。

## API

`eez::daily::ordered_numeral_concatenation_totals(a,radix=10,mod=998244353)`

指定法での連結値の和。前後の順を逆にした組は数えない。 入力は非負 int、基数2以上、法は正。0の桁数は1。

**計算量：** 各整数の桁数の合計に比例する時間、出力外は $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedNumeralConcatenationTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((ordered_numeral_concatenation_totals({1,23,4})==std::vector<int>{0,123,248}));
}
~~~

## 成立する理由

右側の桁数だけ左側全体を桁上げする。以前の値の和とその個数を保つことで、同じ右端を使う全ての連結を一括で加えられる。

**関連問題：** [ABC353D](https://atcoder.jp/contests/abc353/tasks/abc353_d)
