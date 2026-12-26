---
title: 残余票をどう配られても当選できる票数を候補別に求める
documentation_of: ../../daily/algorithm/GuaranteedTopElection.hpp
---

現在票と未配分の $R$ 票が与えられる。ある候補に $x$ 票を確保した後、他候補に残り全票を任意に配る。自分より票が多い候補が $M$ 人未満なら当選する。 全候補それぞれについて当選を保証する最少の $x$ を求める。

## API

`guaranteed_election_votes(votes,seats,remaining)` は元順の `vector<optional<uint64_t>>`。全残票を与えても保証不可なら `nullopt`。現在票は32/64ビット、残余票は64ビットの非負整数。全票数が64ビットを超えたら `overflow_error`。$1\le M\le N$。

~~~cpp
#include "daily/algorithm/GuaranteedTopElection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> v{10,9,1};
    auto a=guaranteed_election_votes(v,1,2);
    assert(a[0]==1 && a[1]==2 && !a[2]);
}
~~~

## 正当性と計算量

相手が負かすには、自分を除く現在上位 $M$ 人を自分の得票より 1 票高くするのが最安。現在点の高い人ほどこの費用は小さい。整列して実質上位の区間を取り、しきい値未満の部分の不足票を累積和で求める。本人が区間内なら本人を抜く。必要票が残余より **大きい** 場合のみ保証が成立し、これは $x$ について単調。

時間 $O(N\log N\log(R+2))$、追加空間 $O(N)$。
