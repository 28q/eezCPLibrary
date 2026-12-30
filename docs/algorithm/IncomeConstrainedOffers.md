---
title: 時刻ごとの資源補充後の累積消費制約付き最大選択重み和
documentation_of: ../../daily/algorithm/IncomeConstrainedOffers.hpp
---

資金零で始まり、各期に一度だけ提示される品を買うか見送る。毎期末に同じ収入を得る。借入なしで実現できる総報酬の最大値を求める。

## API

`eez::daily::income_constrained_offers(offers,income)`

最大報酬と、同じ報酬なら最少の支払額。 各組は (価格,報酬) の非負 int、収入も非負。正報酬がすべて同じなら巨大件数にも対応。それ以外は報酬総和 $H\le 2\cdot10^6$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 同一正報酬なら $O(N\log N)$ 時間・$O(N)$ 空間。それ以外は $O(NH)$ 時間、$O(H)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IncomeConstrainedOffers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=income_constrained_offers({ {2,5},{3,1},{6,4} },3); assert(p.reward==4 && p.spent==6);
}
~~~

## 成立する理由

一般の場合は報酬合計別に最小の既支払額を持ち、今期までに実際に受領した収入を超えない購入だけを追加する。同一報酬なら個数最大化となる。各期の候補を追加し、予算を越えたら選択済みの最高額を一件除くと、最多個数とその最少費用を保つ。

**関連問題：** [CF1974E](https://codeforces.com/contest/1974/problem/E)
