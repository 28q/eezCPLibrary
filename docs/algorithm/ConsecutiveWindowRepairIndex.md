---
title: 固定長の連続増加列を作る最少修正費を接頭辞別に集計する
documentation_of: ../../daily/algorithm/ConsecutiveWindowRepairIndex.hpp
---

整数列と窓長 $K$ を固定する。区間の各接頭辞で、どこかの長さ $K$ の窓を公差一にする最少の点置換数を求め、その総和を返す。

## API

`eez::daily::ConsecutiveWindowRepairIndex(a,k); window_cost(start); prefix_repair_total(l,r)`

窓ごとの置換数、または指定した全接頭辞についての合計。 半開区間 $[l,r)$ の長さ $K$ 以上の接頭辞を数える。それ未満は合計零。$1\le K\le N$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、各窓 $O(1)$、総和 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ConsecutiveWindowRepairIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ConsecutiveWindowRepairIndex q({1,2,1,3,4},2); assert(q.window_cost(1)==1 && q.prefix_repair_total(1,5)==2);
}
~~~

## 成立する理由

公差一なら各位置の $A_i-i$ が等しい。頻度最多の値を残すと最適なので、滑る窓で費用を作る。右に次に安い窓まで同じ費用を払うとした総額を右から蓄え、問い合わせ区間の最初の最安窓で残りを打ち切る。

**関連問題：** [CF2009G2](https://codeforces.com/contest/2009/problem/G2)
