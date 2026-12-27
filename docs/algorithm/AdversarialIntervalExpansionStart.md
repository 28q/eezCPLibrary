---
title: どの隣から順に広がっても必要値に届く最小初期量を求める
documentation_of: ../../daily/algorithm/AdversarialIntervalExpansionStart.hpp
---

列の始点を一つ選び、処理済み区間の左右どちらかの隣へ一箇所ずつ進める。配れる値は一箇所ごとに一ずつ減る。どんな順序でも各点の必要値を満たす最小初期量を求める。

## API

`eez::daily::adversarial_interval_expansion_start(a)`

最少初期量と達成する開始位置。空列は (0,−1)。 必要値は非負の int。最初の点に初期量をそのまま配る。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdversarialIntervalExpansionStart.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=adversarial_interval_expansion_start({1,10,1}); assert(p.initial==10 && p.start==1);
}
~~~

## 成立する理由

始点より左の点 $j$ は右側を先に全て処理すると最も遅く、0始まりで $N-1-j$ 手目。右側の点なら同様に最遅は $j$ 手目。これらの制約の最大を接頭・接尾でまとめれば各始点を定数時間で比較できる。

**関連問題：** [CF1901D](https://codeforces.com/contest/1901/problem/D)
