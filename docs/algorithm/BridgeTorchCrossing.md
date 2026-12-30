---
title: 最大二要素の同時移送と共通帰還資源による最短全移送時間
documentation_of: ../../daily/algorithm/BridgeTorchCrossing.hpp
---

## 問題

全員が左岸におり、各人の通行時間が与えられる。灯りを持つ1人または2人しか渡れず、遅い人の時間がかかるとき、全員が右岸に着く最短時間を求める。

## API

`bridge_torch_crossing(times)` は最短時間・渡る人と戻る人の実行順を返す。

times は uint32_t。crossings は入力番号の組で、同じ番号2つは1人を表す。左から右、右から左の順を交互に実行する。空なら0。

## 計算量

$N$ は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

所要時間順に最速2人を a,b、最遅2人を y,z とする。Rote の橋渡り定理によれば、後ろ2人を同時に渡す費用 a+2b+z と、最速の1人が別々に往復する費用 2a+y+z の小さい方に正規化できる。残る人数を2減らして再帰する。帰りの人を含む手順をこの正規形から直接復元する。[原論文: G. Rote, Crossing the Bridge at Night](https://page.mi.fu-berlin.de/rote/Papers/abstract/Crossing%2Bthe%2Bbridge%2Bat%2Bnight.html)。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BridgeTorchCrossing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> t{1,2,5,10};
    auto s=bridge_torch_crossing(t);assert(s.time==17 && s.crossings.size()==5);
}
~~~
{% endraw %}
