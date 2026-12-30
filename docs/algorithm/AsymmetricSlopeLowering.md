---
title: 辺ごとの上下方向の隣接差制約を満たす最小減算量
documentation_of: ../../daily/algorithm/AsymmetricSlopeLowering.hpp
---

整数列 P の各要素を1ずつ減らし、各辺ごとに与えられた右方向の値の増加幅上限・減少幅上限を満たす。最小総減算量を求める。 最小手数と全点で最大の完成列。

## API

`eez::daily::asymmetric_slope_lowering(p,up,down)`

up[i] は $Q_{i+1}-Q_i$、down[i] は $Q_i-Q_{i+1}$ の非負上限。高さは負でも可。不正上限・長さは std::nullopt。

**計算量：** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AsymmetricSlopeLowering.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,9,0},u{3,1},d{1,2};
    auto a=asymmetric_slope_lowering(p,u,d);
    assert(a && a->moves==7 && a->result[1]==2);
}
~~~

## 成立する理由

各点の高さは、他の任意の点の初期高さにそこからの各辺の上限を足したもの以下。上限が非負なので往復する経路はこの制限を強めない。左から上り上限、右から下り上限を伝える二走査で、全ての制限の最小を同時に達成する。完成値が各点で最大なので削減量の総和も最小。
