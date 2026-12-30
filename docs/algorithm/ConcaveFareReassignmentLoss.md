---
title: 凹費用の始終点対応付けによる総費用最小化の改善量
documentation_of: ../../daily/algorithm/ConcaveFareReassignmentLoss.hpp
---

## 問題

前向きの路線と乗客群の乗降駅が与えられる。駅ごとの乗降人数を変えずに乗車駅と降車駅を対応させ直すとき、元の運賃総額と最小総額の差を求める。

## API

`loss(n, groups, mod)`。`Group{乗車駅,降車駅,人数}` は 0 始まりで前向き。$d$ 区間の運賃は $Nd-d(d-1)/2$。駅で乗降が重なる人同士も対応可能。空群は結果に影響しない。

## 計算量

群数 $G$ に対し時間 $O(G\log G)$、空間 $O(G)$。

## なぜ正しいか

$a\le b\le c\le d$ の二群が別々に $a\to c,b\to d$ と対応しているとき、$a\to d,b\to c$ に換えても総運賃は増えない。運賃の距離当たり増分が非増加だからである。したがって各降車について最も新しい乗車から順に割り当ててよい。同駅では乗車を先に積み、元の運賃との差を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ConcaveFareReassignmentLoss.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=ConcaveFareReassignmentLoss;std::vector<P::Group> a{{0,2,1},{2,5,1}};
    assert(P::loss(6,a)==6);
}
~~~
{% endraw %}
