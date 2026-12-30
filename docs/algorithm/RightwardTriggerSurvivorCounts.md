---
title: 右向き半開区間への再帰削除後の相異なる残存点集合数
documentation_of: ../../daily/algorithm/RightwardTriggerSurvivorCounts.hpp
---

相異なる座標を持つ各点に右向きの半開区間を対応させる。一点を削除すると、その区間内の点も再帰的に削除される。任意個の起点を削除した後の相異なる残存点集合数を求める。

## API

`eez::daily::rightward_trigger_survivors(devices,mod)`

法 $M$ での種類数と、座標順に各単独起動が消す区間の右端（半開）を返す。 devices は (座標,距離) の組。座標は int、距離は非負 int、座標順でなくてよい。座標の重複・不正な法は例外。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RightwardTriggerSurvivorCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=rightward_trigger_survivors({ {0,3},{2,1},{5,2} },100); assert(q.ways==6 && q.end[0]==2);
}
~~~

## 成立する理由

右から処理し、すでに求めた連鎖の先頭をスタックに置く。起動区間がその先頭を含むとき、連鎖丸ごとを取り込める。先頭を残す集合と消す集合は交わらない。右側で先に消えた装置があっても、その装置から右へ波及する集合は消去済みである。

**関連問題：** [ABC158F](https://atcoder.jp/contests/abc158/tasks/abc158_f)
