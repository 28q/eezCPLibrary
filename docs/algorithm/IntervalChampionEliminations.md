---
title: 各区間で一人以外の生存点を消し、最初に消した代表を記録
documentation_of: ../../daily/algorithm/IntervalChampionEliminations.hpp
---

順番に与えられる半開区間で、その時点の生存点のうち指定の代表一人以外を消す。各位置を初めて消した代表を求める。

## API

`eez::daily::interval_champion_eliminations(n, rounds)`

位置ごとの代表の元添字。最後まで消えない点は $-1$。 各 `ChampionRound{left,right,champion}` は区間内の生存代表を指定する。無効な指定は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $M$ 回の操作で時間 $O((N+M)\log(N+2))$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalChampionEliminations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=interval_champion_eliminations(4,{ {0,3,1},{1,4,3} }); assert(v==std::vector<int>({1,3,1,-1}));
}
~~~

## 成立する理由

生存点だけを順序集合に置き、区間の最左候補から走査する。消去した点は以後集合にないので二度処理することはなく、代表を飛ばす追加走査も一ラウンド一回だけである。

**関連問題：** [CF356A](https://codeforces.com/problemset/problem/356/A)
