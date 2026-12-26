---
title: トーラス上で同着した粒を方向の偶奇に応じて4分裂させる
documentation_of: ../../daily/algorithm/ParitySplitFireballs.hpp
---

質量・速度・8方向を持つ粒を正方形トーラス上で同時移動する。同着した2粒以上を合体後、方向の偶奇がそろうかで定まる4方向に同一質量・速度で分裂させ、指定回数後の配置を求める。

## API

`parity_split_fireballs(n,balls,rounds)`。方向は上から時計回りに0..7。複数同着時は新質量＝合計質量/5、新速さ＝平均速さ（切り捨て）、新質量0なら消滅。初期質量和と各手での速度和は int64 内。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ParitySplitFireballs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=parity_split_fireballs(3,{{{0,0},5,1,2},{{0,2},5,1,6}},1);
    assert(x.size()==4 && x.front().mass==2);
}
~~~
{% endraw %}

## 正当性

移動元を一斉に読む段階で行先別に束ねてから、同着数・速度和・質量和・偶奇マスクで次世代を生成する。分裂したばかりの粒が同じ世代でもう一度移動することはない。

## 計算量・制約

初期 $P$ 粒、$R$ 手で時間 $O((R+1)(N^2+P))$、領域 $O(N^2+P)$。初手以降は1セルに最大4粒。
