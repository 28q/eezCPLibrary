---
title: 選択頂点と隣接頂点による木の支配領域サイズ分布
documentation_of: ../../daily/algorithm/TreeServiceNeighborhoodDistribution.hpp
---

## 問題

木の各駅に拠点を置くか選ぶ。拠点自身かその隣に当たる駅がちょうど k 個になる拠点集合の個数を、全ての k について求める。

## API

`TreeServiceNeighborhoodDistribution::solve(parent,mod)`。根を `-1` とする親列と正の32 bit法。`result[k]` が k 駅の被覆に対応する。空の拠点集合も数える。

## 計算量

時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

部分木で、根が未被覆・子により被覆・根自身が拠点の三状態と被覆数を持つ。親子の表を併合すると、根が拠点ならまだ未被覆の子根が一つ増え、子根が拠点なら未被覆の親根が一つ増える。それ以外の覆われ方は変わらない。各駅対が初めて同じ表になる併合で一回ずつ計上できるため二乗時間。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeServiceNeighborhoodDistribution.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto d=TreeServiceNeighborhoodDistribution::solve(std::vector<int>{-1,0},100);
    assert((d==std::vector<std::uint32_t>{1,0,3}));
}
~~~
{% endraw %}
