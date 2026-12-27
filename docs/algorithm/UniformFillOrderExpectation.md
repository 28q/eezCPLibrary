---
title: 未定位置を独立一様に埋めた列の順位値の期待値
documentation_of: ../../daily/algorithm/UniformFillOrderExpectation.hpp
---

各要素が $1,\ldots,M$ または未定の列が与えられる。未定値をそれぞれ独立一様に補い、小さい順の $K$ 番目の値の期待値を求める。

## API

`eez::daily::uniform_fill_order_expectation(a,m,k)`

期待値を $998244353$ 上の剰余で返す。 未定記号は 0。$1\le K\le N<p$、$1\le M<p$、$p=998244353$。

**計算量：** 未定数 $Z$ に対し $O(N+M(Z+1)+\log p)$ 時間、$O(M+Z)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/UniformFillOrderExpectation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(uniform_fill_order_expectation({0,2},2,2)==2);
}
~~~

## 成立する理由

正整数順位値の期待値は、各 $v$ について値が $v$ 以上となる確率の総和。既知の $v$ 未満の個数に、$Z$ 回の一様抽選で $v$ 未満となる二項分布を合わせ、個数が $K-1$ 以下の確率を取る。

**関連問題：** [ABC295E](https://atcoder.jp/contests/abc295/tasks/abc295_e)
