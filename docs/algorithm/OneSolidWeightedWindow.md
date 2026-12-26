---
title: 一つの固定長区間を単色とする二色塗りの最大得点
documentation_of: ../../daily/algorithm/OneSolidWeightedWindow.hpp
---

各点を白か黒にし、選んだ長さ $K$ の一つの区間だけは全体を同色にする。黒い点の重み和を最大化する。

## API

`eez::daily::one_solid_weighted_window(a, k)`

最大得点、採用した半開区間の左端、区間を黒くするかどうか。 $1\le K\le N$ でなければ `invalid_argument`。区間外は正の重みの点のみ黒にすればよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/OneSolidWeightedWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=one_solid_weighted_window({4,-5,2,3},2); assert(p.score==9);
}
~~~

## 成立する理由

区間外は全て自由なので正の重みだけ回収できる。区間内は全黒の総和か全白の 0 の二択。このため窓の総和と正の重みの和を一つずつスライドして全候補を比較できる。

**関連問題：** [AGC008B](https://atcoder.jp/contests/agc008/tasks/agc008_b)
