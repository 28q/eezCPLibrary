---
title: 一回に異なる V 要素へ加算する操作後に上位 P 位になれる添字
documentation_of: ../../daily/algorithm/DistinctApprovalBallotEligibility.hpp
---

初期点が与えられ、各審査員がちょうど $V$ 個の相異なる候補へ一点ずつ加える。同点順位は対象の候補に有利に決めてよい。 各候補について、ある投票で上位 $P$ に入れるかを元の順に返す。

## API

`distinct_approval_ballot_eligibility(scores,judges,v,p)`。$0\le V,P\le N\le10^6$。

~~~cpp
#include "daily/algorithm/DistinctApprovalBallotEligibility.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{4,2,2};auto z=distinct_approval_ballot_eligibility(a,1,2,1);assert(z[0]&&!z[1]&&!z[2]);
}
~~~

## 正当性と計算量

候補自身には全票、また元から上位 $P-1$ 個はいくら増えてもよい。それら以外は目標の最終点を超えない範囲で最大限に投票できる。各列容量は審査員数以下なので、必要な票数まで選んで審査員に循環順に割り振れば全員がちょうど $V$ 個になり重複もない。降順の累積和で容量を評価する。

時間 $O(N\log N)$、空間 $O(N)$。
