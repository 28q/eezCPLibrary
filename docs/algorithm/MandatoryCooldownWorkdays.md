---
title: 間隔下限付き K 点選択で必ず選ばれる位置
documentation_of: ../../daily/algorithm/MandatoryCooldownWorkdays.hpp
---

選択可能位置の二値列が与えられる。互いに隣接する選択位置の添字差を C+1 以上にしてちょうど K 点を選ぶ。全ての有効な選択集合に共通する点を求める。

## API

`eez::daily::mandatory_cooldown_workdays(available, k, cooldown)`

必須日の昇順リスト、または予定なし。 可用日は `vector<bool>`、日付は 0 始まり。回数・休養日数が負なら `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、出力を含む領域 $O(\min(N,K))$。

## 使用例

~~~cpp
#include "daily/algorithm/MandatoryCooldownWorkdays.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=mandatory_cooldown_workdays({true,false,true,false,true},3,1); assert(p && p->size()==3);
}
~~~

## 成立する理由

左から最速と右から最遅の二通りで勤務日を詰めると第 $j$ 勤務日の上下界になる。両者が一致する日は必須。それ以外のある日 $t$ は、$t$ より前の最速勤務の接頭部と $t$ より後の最遅勤務の接尾部を同じ順位でつなげて避けられる。最遅側の境目は最速側より早くないので休養間隔を壊さない。

**関連問題：** [ABC161E](https://atcoder.jp/contests/abc161/tasks/abc161_e)
