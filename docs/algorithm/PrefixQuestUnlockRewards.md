---
title: 順番に解禁する依頼と再挑戦で得られる最大報酬
documentation_of: ../../daily/algorithm/PrefixQuestUnlockRewards.hpp
---

依頼の初回達成は列順にしかできず、各初回達成後は同じ依頼を別報酬で何度でも繰り返せる。回数上限内の最大報酬を求める。

## API

`eez::daily::prefix_quest_unlock_rewards(offers,limit)`

最大値と、達成した初回の件数・反復に選ぶ依頼添字・反復回数を返す。 各組は非負の {初回報酬,再達成報酬}。何もしなくてもよい。反復しない場合の添字は -1。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixQuestUnlockRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=prefix_quest_unlock_rewards({ {4,1},{3,9} },4); assert(p.score==25 && p.repeat_count==2);
}
~~~

## 成立する理由

初回達成した依頼は必ず接頭辞になる。その長さを決めれば、残り回数をその接頭辞の最大反復報酬にまとめて使うのが最適。接頭辞の総和と最大値だけを更新する。

**関連問題：** [CF1914C](https://codeforces.com/contest/1914/problem/C)
