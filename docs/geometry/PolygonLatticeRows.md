---
title: 多角形の水平格子行を整数区間で取得
documentation_of: ../../daily/geometry/PolygonLatticeRows.hpp
---

## 問題

整数頂点の輪郭集合と整数の高さの列に対して、各高さで領域に含まれる格子点の $x$ 座標を整数閉区間の列として求める。
輪郭は偶奇規則で塗り、境界点も含める。

## API

- `eez::daily::polygon_lattice_rows(rings,heights)`：周回順の `IntPoint` 輪郭列と `int64_t` の高さ列を渡す。返値は問い合わせの入力順。
- 各行の `intervals` は昇順で重複・隣接のない整数閉区間、`count` はその格子点数。同じ高さを複数回指定してもよい。
- 各輪郭は単純で、輪郭どうしの境界は接触・交差しないこと。向きは任意。単純性と境界非交差は前提で検査しない。
- 頂点座標は $[-10^9,10^9]$。範囲外、頂点3個未満、長さ0の辺は `invalid_argument`。

~~~cpp
#include "daily/geometry/PolygonLatticeRows.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> rings[]{
        { {0,0},{6,0},{6,6},{0,6} }, { {1,1},{5,1},{5,5},{1,5} }
    };
    const std::int64_t y[]{0,2};
    const auto r=polygon_lattice_rows(rings,y);
    assert(r[0].count==7 && r[1].count==4 && r[1].intervals.size()==2);
}
~~~

## 計算量

高さを昇順に走査し、走査線と交わる辺を交点の順に保つ。交点を有理数で比較して対にし、整数座標へ丸める。
水平辺と頂点の境界点を併合する。

全辺数 $N$、問い合わせ数 $Q$、異なる問い合わせ行で処理する交点・境界情報の総数 $K$、返す区間数の合計 $R$ に対して、
時間 $O((N+Q)\log(N+Q+1)+K+R)$、領域 $O(N+Q+R)$。整数演算は固定幅。
