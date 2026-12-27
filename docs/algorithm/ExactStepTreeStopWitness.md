---
title: 明示した木の乗車駅から指定歩数にある停車駅
documentation_of: ../../daily/algorithm/ExactStepTreeStopWitness.hpp
---

## 問題

木の各問い合わせ (u,k) に対し、u から単純路でちょうど k 辺離れた駅を一つ返す。存在しなければその旨を返す。

## API

`exact_step_tree_stop_witness(parent,queries)`。`(駅,k)` の $k$ は非負 32 bit。$k=0$ は乗車駅自身を返す。

## 計算量

時間・空間 $O(N+Q)$。

## なぜ正しいか

木の直径の二端のうち少なくとも一つは任意の駅からの最遠点になる。よって $k$ 歩の駅が存在するなら、いずれかの直径端への一本道の途中で見つかる。各端を根にした走査中の祖先列から $k$ 段上を参照する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExactStepTreeStopWitness.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=exact_step_tree_stop_witness({-1,0,1,2},{{0,3},{1,5}});
    assert((q==std::vector<int>{3,-1}));
}
~~~
{% endraw %}
