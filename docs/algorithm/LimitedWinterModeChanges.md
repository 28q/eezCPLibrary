---
title: 指定必須位置を含む二値列で1の個数上限付きの最小変化数
documentation_of: ../../daily/algorithm/LimitedWinterModeChanges.hpp
---

長さ N の二値列の一部の位置では1が必須である。1の総数を K 以下にして、初期状態0から隣接時刻で値を切り替える回数を最小化する。

## API

`eez::daily::limited_winter_mode_changes(temperature,k)`

最少回数と、各日の冬装備の有無。不能なら nullopt。 最後に夏装備へ戻す必要はない。気温零は夏装備可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LimitedWinterModeChanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=limited_winter_mode_changes({-1,2,-3,5},3); assert(p && p->changes==2);
}
~~~

## 成立する理由

寒冷日間の空白を全て冬装備で埋めると交換を二回省ける。同じ削減なら短い空白から使うのが最善。最後の空白だけは一回分の削減なので、内部をできるだけ埋めた残量で検討する。

**関連問題：** [CF747D](https://codeforces.com/contest/747/problem/D)
