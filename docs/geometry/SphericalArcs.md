---
title: 球面距離・短い大円弧の補間と交差
documentation_of: ../../daily/geometry/SphericalArcs.hpp
---

球の中心から見た2点の方向に対して中心角を求める。また、短い大円弧の補間位置と、2つの弧の共通部分を求める。

## API

名前空間は `eez::daily::spherical`、方向を表す入力点は `geo3d::Vec` の有限な非零ベクトル。長さは無視して正規化する。結果の点は単位球上。

- `from_latitude_longitude(lat,lon)`：ラジアンの緯度・経度から $(\cos\varphi\cos\lambda,\cos\varphi\sin\lambda,\sin\varphi)$ を求める。緯度・経度の範囲は検査しない。
- `angular_distance(a,b)`：中心角をラジアンで $[0,\pi]$ の範囲で返す。球の半径を掛ければ球面距離。対蹠点の角度は求められるが、短い方の弧の方向は一意でない。
- `interpolate_minor_arc(a,b,t,eps)`：短い大円弧の始点から弧長の比率 $0\le t\le1$ だけ進んだ点。弧をほぼ同一点と判定したときは始点を返す。
- `intersect_minor_arcs(a,b,c,d,eps)`：交わらなければ空、1点なら1点、同じ大円上で正の長さだけ重なるなら端点2つを第1弧に沿う順で返す。

各操作は時間・領域 $O(1)$。短い弧の操作では、中心角が $\pi-\mathrm{eps}$ 以上だと `invalid_argument`。不正な方向・許容値・補間比率も同じ例外。
`eps` でほぼ同点・同一大円・弧端の判定が変わる。既定値は `geo3d::axis_eps`、変更時は既定値以上かつ $0.01$ 未満。角度差の比較に加えて、正規化した法線や方向の内積・外積の比較にも同じ値を使う。厳密判定ではない。

## 使用例

~~~cpp
#include "daily/geometry/SphericalArcs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::spherical;
    const auto overlap = intersect_minor_arcs({1, 0, 0}, {0, 1, 0},
                                               {1, 1, 0}, {0, 1, 0});
    assert(overlap.size() == 2);
    assert(overlap[0].x > 0.7L && overlap[1].y == 1);
}
~~~
