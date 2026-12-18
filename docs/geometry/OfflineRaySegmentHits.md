---
title: 同じ始点からの半直線が最初に当たる線分
documentation_of: ../../daily/geometry/OfflineRaySegmentHits.hpp
---

## 問題

整数座標の閉線分の列と、共通の始点を持つ複数の半直線に対して、各半直線が最初に当たる線分とその位置を求める。

## API

- `offline_ray_segment_hits(origin,segments,directions)`：線分は `RayHitSegment{a,b}`、各半直線は非零の方向ベクトル $d$ で表す。始点と線分端点の座標は絶対値 $10^9$ 以下、方向成分は絶対値 $2\cdot10^9$ 以下。
- 結果は問い合わせ順。交差なしは `nullopt`。あれば入力番号 `segment` と、交点 $origin+t d$ の $t\ge0$ を既約分数 `numerator/denominator` で返す。
- 線分上に始点がある場合は $t=0$。点への退化、共線の重なり、端点接触も扱う。同じ位置に複数の線分がある場合は入力番号最小。

~~~cpp
#include "daily/geometry/OfflineRaySegmentHits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const RayHitSegment s[] = { { {2,-1},{2,1}}, { {3,-2},{3,2}} };
    const IntPoint rays[] = { {4,0}, {-1,0} };
    const auto r=offline_ray_segment_hits({0,0},s,rays);
    assert(r[0] && r[0]->segment==0 && r[0]->numerator==1 && r[0]->denominator==2);
    assert(!r[1]);
}
~~~

## 計算量

線分数 $N$、照会数 $Q$ に対して時間 $O(N\log(N+1)+Q\log(Q+1)+N\log^2(Q+1))$、追加領域 $O(N+Q)$。

各線分に当たる方向は連続した角度区間になる。半回転以内では2本の線分への近さの順序は高々1回入れ替わるので、区間追加の Li Chao 木で最初の交点を求める。分数の比較は整数演算のみ。
