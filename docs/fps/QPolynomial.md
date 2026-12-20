---
title: 転倒数分布・q 二項係数・標準 Young 盤の major index
documentation_of: ../../daily/fps/QPolynomial.hpp
---

## 問題

順列や多重集合の並べ方を転倒数別に数えたい。巨大な n に対しても、必要な次数までの q 多項式を構成する。

## API

全関数で最後の引数 D は最大次数。戻り値の長さは D+1 で、添字 i が統計量 i の個数。法は 998244353。

- `q_factorial(n,D)` は n 要素の順列の転倒数分布。
- `q_binomial(n,k,D)` は長さ n で 1 が k 個の 01 列の転倒数分布。
  $k\times(n-k)$ 長方形に収まる整数分割の面積分布でもある。k が n を超えると全成分 0。
- `q_multinomial(counts,D)` は各文字が指定個数だけある列の転倒数分布。
  counts は `uint64_t` の列。総和が 64 bit に収まらなくてもよい。
- `tableau_major_index(rows,D)` は各行の長さを `size_t` の広義単調減少列で与えた標準 Young 盤について、
  $i+1$ が i より下の行にあるような i の総和の分布を返す。順序違反は `std::invalid_argument`。

## 計算量

入力列長を L とすると時間 $O(L+D\log(D+2))$、追加領域 $O(D)$。$D<2^{22}$。
各因子 $1-q^i$ の指数をまとめて Euler 変換する。Young 盤は q フック長公式を使い、最小次数を超えない範囲で必要なフックを数える。

## 使用例

~~~cpp
#include "daily/fps/QPolynomial.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    assert(q_factorial(3,4)==Series({1,2,2,1,0}));
    assert(q_binomial(4,2,4)==Series({1,1,2,1,1}));
    std::vector<usize> rows{2,1};
    assert(tableau_major_index(rows,3)==Series({0,1,1,0}));
}
~~~
