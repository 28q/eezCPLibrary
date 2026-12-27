---
title: 左から足す・掛ける二択で得られる剰余の分布を求める
documentation_of: ../../daily/algorithm/AddMultiplyFoldCounts.hpp
---

非空の整数列がある。左から次の項を足すか掛けるかを毎回選び、各回の結果を $M$ で割った剰余にする。最終値ごとの操作列の個数を求める。

## API

`eez::daily::add_multiply_fold_counts(values,m,count_mod=998244353)`

各剰余への到達手順数を、別に指定した法で返す。 $M,\mathrm{count\_mod}>0$。負の入力は非負剰余に変換。二つの操作が同じ結果でも別の手順として数える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NM)$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AddMultiplyFoldCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((add_multiply_fold_counts({2,3},5)==std::vector<int>{1,1,0,0,0}));
}
~~~

## 成立する理由

途中の値の剰余だけで次の加算・乗算の行き先が決まる。各状態の個数をその二つの行き先へ加えると手順の重なりなく数えられる。

**関連問題：** [ABC220D](https://atcoder.jp/contests/abc220/tasks/abc220_d)
