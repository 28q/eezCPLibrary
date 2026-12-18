---
title: 軸平行な3次元直方体の和集合の体積
documentation_of: ../../daily/geometry/BoxUnionVolume.hpp
---

整数端点を持つ軸平行な直方体の列に対して、重なりを一度だけ数えた和集合の体積を求める。

## API

- `eez::daily::box_union_volume(boxes)`：`AxisAlignedBox3{xl,xr,yl,yr,zl,zr}` の列を受け取り、3軸の半開区間の直積の和集合の体積を `uint64_t` で厳密に返す。面・辺だけの接触は体積に影響しない。
- 座標は `int64_t` 全域。1軸でも端点の大小が逆なら `invalid_argument`。そうでなく長さ0の軸を含む箱は無視する。空の入力または全箱が無視されるなら体積0。
- 体積が `UINT64_MAX` を超えると `overflow_error`。座標差が `INT64_MAX` を超えても、結果が `uint64_t` に収まる場合は扱える。

x方向のスラブごとに yz 平面の長方形の和集合の面積を計算する。
全箱数を $N$、体積が正の箱数を $B>0$ とすると、時間 $O(N\log(B+1)+B^2\log(B+1))$、追加領域 $O(N)$。$B=0$ なら箱の検査だけで $O(N)$ 時間。

## 適用例

「3Dの箱形領域の重複を取り除いて、実際に覆われる体積を求める」。

## 使用例

~~~cpp
#include "daily/geometry/BoxUnionVolume.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const AxisAlignedBox3 boxes[]{ {0, 2, 0, 2, 0, 2}, {1, 3, 0, 2, 0, 2}};
    assert(box_union_volume(boxes) == 12);
}
~~~
