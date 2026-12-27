---
title: 隣接積に上限のある正整数列を数える
documentation_of: ../../daily/algorithm/AdjacentProductBoundWordCounts.hpp
---

各項を $1$ から $N$ の間で取る。隣り合う二項の積がすべて $N$ 以下となる長さ $K$ の列の個数を求める。

## API

`eez::daily::adjacent_product_bound_word_counts(n,k,mod=1000000007)`

指定法で列数を返す。長さ 0 は空列一つ。 $1\le N\le10^{10}$、$K\ge0$、法は正 int。

**計算量：** $D=O(\sqrt N)$ 個の商区間を用い、$O(D\log D+KD)$ 時間、$O(D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentProductBoundWordCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(adjacent_product_bound_word_counts(3,2)==5);
}
~~~

## 成立する理由

末尾が $v$ のとき直前は $\lfloor N/v\rfloor$ 以下でよい。商が同じ $v$ は以降の個数が等しいのでまとめ、区間長を掛けた累積和で遷移する。

**関連問題：** [ABC132F](https://atcoder.jp/contests/abc132/tasks/abc132_f)
