---
title: 点を順に消したあとに残る連結区間の最大総和を求める
documentation_of: ../../daily/algorithm/DeletedComponentSums.hpp
---

各点を与えられた順に取り除き、穴をまたがない極大な残存区間全体の和の最大値を毎回求める。

## API

`eez::daily::deleted_component_sums(a,order)`

各削除後の最大成分和（0との大きい方）。 負値も可。部分区間でなく極大成分を評価する。削除順は0始まりの置換。不正なら `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DeletedComponentSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=deleted_component_sums({3,-8,4},{1,0,2});
    assert(x==std::vector<std::int64_t>({4,4,0}));
}
~~~

## 成立する理由

逆順に一点を復活させると左右にある高々二つの成分と結合する。成分の両端に対端と総和を記録すれば、結合対象の取得は定数時間。古い和を多重集合から消すので、負値のため結合後の最大値が下がっても正しい。

**関連問題：** [LC2382](https://leetcode.com/problems/maximum-segment-sum-after-removals/)
