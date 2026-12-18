---
title: 二項係数行の p 進付値分布
documentation_of: ../../daily/math/BinomialValuationHistogram.hpp
---

## 問題

非負整数 \(n\) と素数 \(p\) が与えられる。\(0\le k\le n\) を動かしたとき、\(\binom{n}{k}\) に含まれる \(p\) の指数ごとの個数を求める。

## API

`binomial_valuation_histogram(n,p)`

添字 \(e\) が \(p\) の指数。末尾の 0 を省く。素数でない基数は例外。
\(n,p\) は符号なし 64 ビット。行の要素数が \(2^{64}\) になりうるので、個数がちょうど \(2^{64}\) のときは `two_to_64=true`、それ以外は `value` に個数を返す。
\(D\) は \(n\) の p 進桁数。二項係数そのものは計算しない。

## 計算量

時間 \(O(D^2)\)、領域 \(O(D)\)。素数判定は別。

## 使用例

~~~cpp
#include "daily/math/BinomialValuationHistogram.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto h=eez::daily::binomial_valuation_histogram(4,2);
    assert(h.size()==3 && h[0].value==2 && h[1].value==1 && h[2].value==2);
}
~~~
