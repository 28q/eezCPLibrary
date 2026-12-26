---
title: 禁止和の区間を作らない分割の通り数を求める
documentation_of: ../../daily/algorithm/ForbiddenBlockSumSplits.hpp
---

整数列を任意個数の非空な連続区間に分割する。どの区間和も指定された禁止集合に含まれない分割の個数を求める。

## API

`eez::daily::forbidden_block_sum_splits(a,forbidden,mod)`

指定した正の整数を法とする分割数。空列の空分割は一通り。 負数と非素数法、空の禁止集合を許す。禁止値の重複は一度だけ扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(K\log(K+2)+N(F+1)\log(N+2))$ 時間、$O(N+K)$ 空間。$K$ は禁止値の入力個数、$F$ は異なる禁止値数。

## 使用例

~~~cpp
#include "daily/algorithm/ForbiddenBlockSumSplits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(forbidden_block_sum_splits({1,1,1},{2},100)==2);
}
~~~

## 成立する理由

最後の区間の直前を全ての区切り位置から選ぶ。累積和が「現在の累積和から各禁止値を引いたもの」に等しい場合だけを、累積和別の分割数から引く。

**関連問題：** [ABC370E](https://atcoder.jp/contests/abc370/tasks/abc370_e)
