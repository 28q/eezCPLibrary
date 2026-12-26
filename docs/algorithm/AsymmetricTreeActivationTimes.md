---
title: 駅別の受信遅延で全駅に広がるまでの時間
documentation_of: ../../daily/algorithm/AsymmetricTreeActivationTimes.hpp
---

## 問題

木の駅ごとに受信遅延がある。一駅から同時に隣接駅へ伝播し、受信した駅が同じように伝播するとき、各始点から全駅への完了時間を求める。

## API

`asymmetric_tree_activation_times(parent, delay)`。遅延は駅に進入するときだけかかる非負の `uint32_t`。開始駅は時刻 0 に活動済み。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

木の道は一意なので到達時刻は始点を除く頂点遅延の和。子側の最遠到達を後順で求め、親側の最遠到達を前順で渡す。子側を除いた最大は兄弟方向の上位二つと親方向から定数時間で選べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AsymmetricTreeActivationTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((asymmetric_tree_activation_times({-1,0,1},{1,2,4})==std::vector<std::uint64_t>{6,4,3}));
}
~~~
{% endraw %}
