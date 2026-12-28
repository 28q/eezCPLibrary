---
title: 対応する二端点から平面の平行移動または回転中心を決定する
documentation_of: ../../daily/algorithm/RigidSegmentMotion.hpp
---

向き付き線分が同じ長さの線分へ向きを保つ剛体運動で移る。恒等・平行移動・回転を区別し、平行移動量または回転中心と角度を求める。

## API

`rigid_segment_motion(a,b,after_a,after_b,eps)`。非退化、長さが許容差で等しいこと。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RigidSegmentMotion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=rigid_segment_motion({0,0},{1,0},{1,1},{2,1});assert(z.kind==SegmentMotionKind::translate);
}
~~~
{% endraw %}

## 正当性

端点差の比から回転Rを決める。同方向なら両端共通の並進、そうでなければ中心pは(p−Rp)=a′−Raで一意。

## 計算量・制約

時間・空間 $O(1)$。小角回転の中心は数値的に悪条件。
