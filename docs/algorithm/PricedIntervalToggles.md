---
title: 費用付き指定区間のビット反転による最小変換費用
documentation_of: ../../daily/algorithm/PricedIntervalToggles.hpp
---

指定された価格付き区間を選んで二値列を反転し、目標へ合わせる。 最小費用と、実際に反転する元の区間 ID。

## API

`eez::daily::priced_interval_toggles(p,q,windows)`

区間は [left,right)、価格は非負。端点の連結成分ごとに奇境界 22 点まで。全体で 22 を超えても成分が分かれれば処理できる。不正・不能は `std::nullopt`、容量や費用上限は例外。N<INT_MAX。

**計算量：** 各成分を頂点 $V_c$、辺 $E_c$、奇境界 $T_c$ として、前処理のほかに $O(\sum_c[T_c(E_c+V_c)\log(E_c+2)+T_c2^{T_c}])$ 時間。空間はグラフと最大成分の $O(2^{T_c}+T_c^2)$ 表。

## 使用例

~~~cpp
#include "daily/algorithm/PricedIntervalToggles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(3),q{1,0,1};
    std::vector<PricedToggleWindow> w{ {0,3,2},{1,2,1},{0,1,4},{2,3,4} };
    assert(priced_interval_toggles(p,q,w)->cost==3);
}
~~~

## 成立する理由

各区間の反転は左右端の差分ビットだけを切り替える。よって [l,r) を端点 l,r の辺とみなすと、不一致ビット列が変化する境界だけを奇次数とする辺集合を選べばよい。どの連結成分も奇次数点は偶数個必要で、成分間の選択は独立。同成分内だけで端点を詰めて SmallTerminalTJoin で最短の端点対経路を組み、元の区間 ID へ戻す。
