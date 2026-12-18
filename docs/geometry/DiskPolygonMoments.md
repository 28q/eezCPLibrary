---
title: 円盤と多角形の共通部分の面積・重心・二次モーメント
documentation_of: ../../daily/geometry/DiskPolygonMoments.hpp
---

## 問題

円盤と単純多角形に対して、共通部分の面積、面積重心、円盤の中心を原点とする二次の面積モーメントを求める。

## API

- `eez::daily::planar::disk_polygon_moments(polygon,center,radius)`：周回順の頂点列と円盤を渡す。時計回り・反時計回りは問わない。穴なしの単純多角形が前提。
- `area` は面積、`centroid` は元の座標系での面積重心（円盤中心からの差ではない）。面積0を返す場合は `centroid=nullopt`、各モーメントも0。
- `xx,xy,yy` は円盤中心を $(c_x,c_y)$ とした $(x-c_x)^2$、$(x-c_x)(y-c_y)$、$(y-c_y)^2$ の面積積分。
- 各座標は有限で絶対値 $10^{12}$ 以下。半径は0または $[10^{-12},10^{12}]$。範囲外は `invalid_argument`。頂点3個未満または半径0なら面積0。ただし先に中心・全頂点・半径の範囲を検査する。
- `long double` による近似。`xx` と `yy` は丸めで負になった場合に0へ補正し、`xy` は負にもなり得る。ほぼ接する場合、極小の共通部分、座標と半径の桁が大きく異なる場合には、高い相対精度を保証しない。

~~~cpp
#include "daily/geometry/DiskPolygonMoments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const Point left[]{ {-2,-2}, {0,-2}, {0,2}, {-2,2} };
    const auto r=disk_polygon_moments(left,{0,0},1);
    assert(r.centroid && std::abs(r.area-std::numbers::pi_v<long double>/2)<1e-12L);
    assert(r.centroid->real()<0);
}
~~~

## 計算量

各辺を円周との交点で分け、円盤中心との符号付き三角形または扇形の積分を足す。
頂点数 $N$ に対して時間 $O(N)$、追加領域 $O(1)$。
