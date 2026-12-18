---
title: 重み付き森の半径制約付き頂点被覆 (WeightedForestRadiusCover)
documentation_of: ../../daily/tree/WeightedForestRadiusCover.hpp
---

辺の長さが 1 の森、被覆対象の頂点、各頂点の設置費用と設置可否、距離上限 $R$ が与えられる。各対象から距離 $R$ 以内に設置頂点が少なくとも 1 個あるように選び、費用の総和を最小化する。

## 問題例

候補地ごとに異なる費用で施設を建て、指定された頂点すべてを距離 $R$ 以内の施設でカバーする。

## API
- `minimum_weight_forest_radius_cover(sites, edges, radius)`: 最小費用と設置頂点列を返す。不可能なら `nullopt`。
- `ForestRadiusSite{cost, required, placement}`: 負の費用を許す。`required` は被覆対象かどうか。`Placement` は `Optional / Forbidden / Forced`。
- 0-indexed の無向森。閉路、多重辺、自己ループ、範囲外頂点、負の半径は例外。許可される設置点の非負費用の和・負費用の和がそれぞれ `int64_t` に収まらない場合は例外。空の森の費用は 0。
## 計算量

時間$O(N(R+2)^4\log(R+2))$、領域$O(N(R+2)^2)$。
半径は頂点数より大きくする必要がない。各マージでは実際に到達した状態の組だけを列挙する。最深の未被覆点に別の枝から届くなら、同じ枝のより浅い点すべてにも届く。届かない場合、残りの点の最大深さは変わらない。根に未被覆点を残さず、DP の遷移を逆にたどって設置点を復元する。 C++20、AVX2 不要です。

各部分木で最も近い設置点までの距離と未被覆点の最大深さを状態とし、子の状態をマージする。小さい半径向け。

```cpp
#include "daily/tree/WeightedForestRadiusCover.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using S = ForestRadiusSite;
    const std::vector<S> sites{ {1,true}, {8,true}, {1,true}, {3,true} };
    const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3} };
    const auto answer = minimum_weight_forest_radius_cover(sites, edges, 2);
    assert(answer && answer->cost == 1 && answer->centers == std::vector<int>{2});
}
```
