---
title: 独立一様な始点から二種類の固定距離祖先ジャンプで訪問する頂点数の期待値
documentation_of: ../../daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp
---

## 問題

根付き木で二人が独立一様に出発駅を選ぶ。各自が出発駅と、指定歩幅ずつ根へ戻るたびに到達する駅を塗る。少なくとも一度塗られる駅数の期待値を求める。

## API

`TwoStrideAncestorPaintingExpectation::visits(parent,step)` は各駅を塗る出発駅数。`expected(parent,a,b)` は独立一様な二人の和集合の大きさの期待値。根だけ親を `-1`、歩幅は正とする。

## 計算量

構築を含め各 API とも時間・空間 $O(N)$。

## なぜ正しいか

探索スタック上の根道から、各駅のちょうど指定歩幅上の祖先を記録する。下からその祖先に通過元数を足せば、その駅に至る全出発駅数になる。二人は独立なので各駅で少なくとも片方が塗る確率を加算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0};
    auto counts=TwoStrideAncestorPaintingExpectation::visits(p,1);
    assert(counts==std::vector<int>({3,1,1}));
}
~~~
{% endraw %}
