---
title: 座標と頂点別移動力に共通倍率を掛ける全点到達の最小倍率
documentation_of: ../../daily/algorithm/UniformJumpPowerToReachAll.hpp
---

## 問題

座標と跳躍力を持つ地点に対し、跳躍力を共通倍率で強化する。どこか一点から全地点へ渡れる最小非負整数倍率と始点を求める。

## API

`uniform_jump_power_to_reach_all(points)`。各 `JumpPlatform{x,y,power}` は符号付き 32 ビット座標と正の `uint32_t` の力。1 地点以上。

## 計算量

最大の一跳び必要倍率を $W$ として時間 $O(N^2\log(W+2))$、空間 $O(N^2)$。

## なぜ正しいか

各方向の直接移動に必要な倍率を整数切り上げで用意する。倍率を固定すると全域到達できる始点があるかの問題。全点 DFS の最後の探索根以外は、後から探索された根に届かないから候補から外れる。候補から再探索して確定し、単調性により倍率を二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformJumpPowerToReachAll.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=uniform_jump_power_to_reach_all({{0,0,1},{6,0,3}});
    assert(z.first==2 && z.second==1);
}
~~~
{% endraw %}
