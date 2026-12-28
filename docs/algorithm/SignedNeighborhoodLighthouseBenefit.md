---
title: 木の灯台が照らす駅の符号付き価値和最大化
documentation_of: ../../daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp
---

## 問題

木の駅に正負の価値がある。任意の駅へ灯台を置き、その駅と隣駅を照らす。重複を一度だけ数えるとき、照らされる駅の価値和の最大値を求める。

## API

`SignedNeighborhoodLighthouseBenefit::maximum(parent,beauty)` が `int64_t` を返す。各価値は符号付き 32 bit。灯台の費用はなく、一本も置かない選択も許す。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

頂点ごとに、親が点灯するか・自分が点灯するかを固定する。子の最適値を統合し、点灯する子が一つ以上ある場合と一つもない場合だけを分ける。親・自分・子のいずれかが点灯すれば自分の価値を一回加える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1};
    std::vector<std::int32_t> w{-5,2,9};
    assert(SignedNeighborhoodLighthouseBenefit::maximum(p,w)==11);
}
~~~
{% endraw %}
