---
title: 円環で駒を時計回りに配り移動距離の二乗和を最小化する
documentation_of: ../../daily/algorithm/CircularBarnEnergy.hpp
---

## 問題

各位置の供給個数 $P$ と需要個数 $Q$ が与えられる。各駒を時計回りに割り当てるとき、個別の移動距離の二乗和を最小にする。

## API

`circular_barn_energy(p,q)` は最小エネルギーと供給元・需要先の数量対応を返す。

入力数は uint32_t。総数違いは nullopt。最小費用が uint64_t を越えると overflow_error。assignments は (from,to,count) で、個数分に展開しない。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

累積供給差分が最小の位置で円環を切れば、時計回りに読む全接頭辞の供給が需要以上になる。円環を周期的な直線に展開すると、出発順と逆になった2つの到着を交換しても順方向の条件を壊さず、二乗和は増えない。順対応のうち切断点をまたぐ個数が最小のものは各出発に最も早い到着を対応させる。これが展開後のFIFO割当で、切断点をまたぐ必要もない。[USACO Circular Barn](https://usaco.org/index.php?cpid=621&page=viewproblem2) は各需要が1の例。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularBarnEnergy.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{2,0,0}, q{0,1,1};
    auto s=circular_barn_energy(p,q);assert(s && s->energy==5);
}
~~~
{% endraw %}
