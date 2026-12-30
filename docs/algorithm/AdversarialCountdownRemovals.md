---
title: 降順の閾値以下の削除と敵対的な点加算の最大反復回数
documentation_of: ../../daily/algorithm/AdversarialCountdownRemovals.hpp
---

最初に $k$ を選ぶ。$t=k,k-1,\ldots,1$ の順に、自分は値が $t$ 以下の品を一つ除き、敵は残りの好きな一品に $t$ を足す（空の場合は何もしない）。 相手の選択にかかわらず最後まで除去できる最大の $k$ を求める。

## API

`max_guaranteed_countdown(values)` は最大段階数。非負32ビット値。$k=0$ は常に可。

~~~cpp
#include "daily/algorithm/AdversarialCountdownRemovals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,1,1}; assert(max_guaranteed_countdown(a)==2);
}
~~~

## 正当性と計算量

敵に加算された品は非負値なので $t$ 以上になり、以後の上限 $t-1$ 以下ではもう選べない。自分にとって小さい値ほど将来使いやすいので、今は最大の合法値を取るのが最善。敵は未使用の最小値を封じるのが最悪。残った値の小さい順の列が各成分で小さい方が自分に不利にならないという交換で両者の選択を正当化できる。$k$ を 1 減らせば、最初のゲームの第 1 段階終了後より多い有効品から同じ残り段階を始められるので可能性は単調。

時間 $O(N\log^2(N+2))$、空間 $O(N)$。
