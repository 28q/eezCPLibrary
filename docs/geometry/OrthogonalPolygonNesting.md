---
title: 直交多角形の輪郭の包含関係と穴を除いた面積
documentation_of: ../../daily/geometry/OrthogonalPolygonNesting.hpp
---

## 問題

辺が座標軸に平行な単純多角形の輪郭集合に対して、各輪郭を直接含む最小の輪郭と、入れ子の深さを求める。
また、各輪郭から子の輪郭の内部を除いた面積と、奇数個の輪郭の内部にある領域の面積を求める。

## API

- `eez::daily::orthogonal_polygon_nesting(rings)`：輪郭の列を `span<const vector<IntPoint>>` で渡す。
- 返値の `rings[i]` は元の入力順。空入力の結果は空の輪郭列と面積0。`parent` は0始まりの番号または `nullopt`、外側の根の `depth` は0。
- `area_twice` は輪郭の面積の2倍、`exclusive_area_twice` は直接の子の面積を除いた値。全体の偶奇塗りつぶしの面積の2倍は `odd_even_area_twice`。面積の各値は `uint64_t`。
  深さ0の外側輪郭を塗り、深さ1を穴にし、深さ2の島を再び塗る（以後も交互）。
- 輪郭は任意の向きで、終端に始点を重ねない。輪郭同士の境界は接触・交差しないこと。単純性と境界の非接触は呼び出し側の前提で、検査しない。
- 各座標は $[-10^9,10^9]$。頂点4個未満、斜辺、長さ0の辺、面積0、範囲外の座標は `invalid_argument`。

~~~cpp
#include "daily/geometry/OrthogonalPolygonNesting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> rings[]{
        { {1,1}, {2,1}, {2,2}, {1,2} },
        { {0,0}, {4,0}, {4,4}, {0,4} }
    };
    const auto x = orthogonal_polygon_nesting(rings);
    assert(x.rings[0].parent == 1 && x.rings[0].depth == 1);
    assert(x.odd_even_area_twice == 30);
}
~~~

## 計算量

各輪郭の左端の垂直辺から左へ半整数の高さでレイを伸ばす。
最初に当たる辺の右側が内部ならその輪郭が親、外部ならその輪郭の親を引き継ぐ。
辺とレイを $x$ の昇順に処理し、高さの区間を最後に覆った垂直辺を管理する。

全辺数 $E$ に対して時間 $O(E\log(E+1))$、領域 $O(E)$。
