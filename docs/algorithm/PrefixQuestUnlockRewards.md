---
title: 接頭辞解禁と値別反復選択による回数制限付き最大報酬
documentation_of: ../../daily/algorithm/PrefixQuestUnlockRewards.hpp
---

各位置に初回選択重みと反復選択重みが与えられる。初回選択は添字順でなければならず、選択済み位置は何回でも反復選択できる。回数上限内の最大重み和を求める。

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
