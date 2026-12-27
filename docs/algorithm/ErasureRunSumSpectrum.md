---
title: 残る総和ごとの最少連続区間削除数
documentation_of: ../../daily/algorithm/ErasureRunSumSpectrum.hpp
---

非負整数列から互いに素な連続区間をいくつか消す。指定上限以下の各総和について、残存要素の和をその値にする最少区間数を求める。

## API

`eez::daily::erasure_run_sum_spectrum(a,limit)`

目標和 $0$ から $S$ までの最少削除区間数。実現不能なら -1。 空列・ゼロ値・全削除に対応する。非負 int の値と上限を扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(S+1))$ 時間、$O(S+1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ErasureRunSumSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=erasure_run_sum_spectrum({1,2,1},4); assert((x==std::vector<int>{1,1,1,1,0}));
}
~~~

## 成立する理由

処理済み末尾が残ったか消えたかを別に持つ。残すと和が増え、消すときは直前まで残していた場合だけ新しい削除区間が一つ増える。

**関連問題：** [ABC275F](https://atcoder.jp/contests/abc275/tasks/abc275_f)
