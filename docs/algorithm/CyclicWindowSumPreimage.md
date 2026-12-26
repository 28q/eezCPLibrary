---
title: 円環の各窓の和と上下限から元列を構成する
documentation_of: ../../daily/algorithm/CyclicWindowSumPreimage.hpp
---

幅 $K$ の円環窓の和と各点の許容閉区間が与えられる。すべての条件を満たす整数列を一つ求める。

## API

`eez::daily::cyclic_window_sum_preimage(sums,k,lower,upper)`

実現列。解がなければ `nullopt`。 `sums` は `vector<int64_t>`、上下限は `vector<int>`。$1\le K\le N$。長さ・窓幅不正は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicWindowSumPreimage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=cyclic_window_sum_preimage({3,5,4},2,{0,0,0},{5,5,5});
    assert(x && *x==std::vector<int>({1,2,3}));
}
~~~

## 成立する理由

隣り合う窓の差から $x_{i+K}-x_i=S_{i+1}-S_i$（添字は円環）が得られる。$g=\gcd(N,K)$ 個の巡回ごとに基準値を一つ選べば残りは決まる。閉路の整合と各点の上下限を調べ、基準値をその下限に置く。一つの窓には各巡回から $K/g$ 点が現れるため、足りない和が $K/g$ の倍数かつ基準値の余裕で埋まれば構成できる。残る窓は差の式からすべて一致する。
