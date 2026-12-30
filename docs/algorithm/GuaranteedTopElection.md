---
title: 残余加算の任意配分に対する上位 M 位の保証に必要な加算量
documentation_of: ../../daily/algorithm/GuaranteedTopElection.hpp
---

現在値の列と未配分の非負整数 $R$ が与えられる。要素 $i$ に $x$ を加えた後、残り $R-x$ を他要素へ任意に配分する。 自分より大きい要素が常に $M$ 個未満となる最小の $x$ を各要素について求める。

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
