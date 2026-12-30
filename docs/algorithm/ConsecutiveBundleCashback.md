---
title: 各区間で安い floor(長さ/C) 項を無料とする最小分割費用
documentation_of: ../../daily/algorithm/ConsecutiveBundleCashback.hpp
---

費用列を順序を保って非空区間に分割する。長さ s の区間では小さい方から floor(s/C) 個の費用を除外できる。残る費用の総和を最小にする分割を求める。

## API

`eez::daily::consecutive_bundle_cashback(prices,c)`

最小支払額と、一品ずつ無料にできる長さ $C$ の会計開始位置。ほかの品は個別会計でよい。 各価格は非負、$C$ は正。自由に品を組み替えるまとめ買いとは異なる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ConsecutiveBundleCashback.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=consecutive_bundle_cashback({3,1,6,5,2},2); assert(p.cost==11);
}
~~~

## 成立する理由

長い会計は、長さ $C$ の区間と端数に分けられる。各区間の最安品の和は元会計全体の同数の最安品の和以上なので、損はしない。固定窓の最小値を両端キューで算出し、重ならない窓の還元額を DP で最大化する。

**関連問題：** [CF940E](https://codeforces.com/contest/940/problem/E)
