---
title: 交互に一個か二個を処理し片方の費用を最小にする
documentation_of: ../../daily/algorithm/AlternatingTowerSessions.hpp
---

並んだ仕事を二人が交互に処理する。一回で先頭から一個または二個を選び、先手だけがその仕事の費用を支払う。二人が協力するときの最小総費用を求める。

## API

`eez::daily::alternating_tower_sessions(costs)`

最小費用と各交代時に処理する個数。 費用は非負。先手から開始し、最終回でも残りを超えては取れない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingTowerSessions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=alternating_tower_sessions({1,0,1,1,0,1,1,1}); assert(p.cost==2);
}
~~~

## 成立する理由

未処理の先頭と次の担当者だけで以後の選択肢が決まる。可能な一個・二個について、先手なら費用を加え後手なら無料とし、小さい方を末尾から保存する。

**関連問題：** [CF1418C](https://codeforces.com/contest/1418/problem/C)
