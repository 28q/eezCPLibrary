---
title: 一方の種類の品を残し他方を外す二条件を、同時に満たせる最多票を求める
documentation_of: ../../daily/algorithm/TwoKindConsistentBallots.hpp
---

各投票者は二種類のうち一方の品を残し、他種類の品を外すことを要求する。同じ品を残すか外すかは全員に共通。 矛盾なく全条件を満たせる投票者の最大集合を返す。

## API

`two_kind_consistent_ballots(votes)`。KeepRejectBallotのkeep_firstは第一種類の品を残すか、keepとdiscardは各種類内の品ID。投票2000件以下。

~~~cpp
#include "daily/algorithm/TwoKindConsistentBallots.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<KeepRejectBallot> v{ {true,1,2},{false,2,1} };assert(two_kind_consistent_ballots(v).size()==1);
}
~~~

## 正当性と計算量

同じ種類を残す投票同士は矛盾しない。反対の投票のどちらかのkeepが他方のdiscardに一致するときだけ辺を張ると、満たせる集合は二部グラフの独立集合になる。既存の二部マッチングから最小頂点被覆を求め、その補集合を返す。

票数 $N$、矛盾辺数 $E$ で時間 $O(N^2+E\sqrt N)$、空間 $O(N+E)$。
