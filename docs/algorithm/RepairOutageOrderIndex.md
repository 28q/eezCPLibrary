---
title: 休業期間の前後で生産上限が切り替わる受注数を求める
documentation_of: ../../daily/algorithm/RepairOutageOrderIndex.hpp
---

日別受注数を更新し、指定区間を休業したときの出荷総数を求める。休業前と後では一日あたり生産上限が異なり、注文はその日だけ有効。

## API

`eez::daily::RepairOutageOrderIndex(n,before,after); set(i,x); add(i,x); fulfilled(l,r)`

現在の受注を反映した最大出荷件数。 窓は0始まり半開で空でも可。件数・能力は非負。add は追加専用、set は減らす変更にも使える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、更新・取得 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RepairOutageOrderIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RepairOutageOrderIndex q(3,2,5); q.add(0,7); q.add(2,4); assert(q.fulfilled(1,2)==6);
}
~~~

## 成立する理由

各日の実出荷数は受注とそのときの能力の小さい方で決まる。二つの能力ごとにこの寄与を持ち、休業区間の前を第一の木、後ろを第二の木から集める。

**関連問題：** [CF627B](https://codeforces.com/contest/627/problem/B)
