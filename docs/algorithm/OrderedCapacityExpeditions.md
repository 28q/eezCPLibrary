---
title: 一日の最大負荷と件数上限が担当者ごとに違う作業を詰める
documentation_of: ../../daily/algorithm/OrderedCapacityExpeditions.hpp
---

順序付きの非負整数列と、選択候補ごとの値上限・長さ上限が与えられる。各回に候補を1つ選び、最大値がその上限以下かつ長さがその上限以下の接頭辞を削除する。空列にする最少回数を求める。

## API

`eez::daily::ordered_capacity_expeditions(loads,workers)`

日ごとの担当者番号と担当区間。全て処理できなければ nullopt。 担当者は何日でも再利用可。負荷と能力は非負、件数上限は正。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedCapacityExpeditions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ordered_capacity_expeditions({3,3,5},{ {3,2},{5,1} }); assert(p && p->size()==2);
}
~~~

## 成立する理由

必要な件数以上を扱える担当者の最大能力を件数別に後ろから集める。一日で可能な最長の先頭区間を取っても、他の計画の残りの日から済んだ仕事を除けるので、日数は増えない。

**関連問題：** [CF1257D](https://codeforces.com/contest/1257/problem/D)
