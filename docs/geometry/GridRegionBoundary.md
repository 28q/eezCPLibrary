---
title: 二値格子の領域境界閉路・穴・斜め接触
documentation_of: ../../daily/geometry/GridRegionBoundary.hpp
---

真偽値の長方形グリッドに対して、真のマスの和集合の境界を、格子の角を結ぶ単位辺の閉路として列挙する。

## API

- `eez::daily::grid_region_boundary(occupied)`：格子の角の座標を `(row,column)` の列で返す。マスの添字ではなく、行は0～$H$、列は0～$W$ の角。始点を末尾に繰り返さないので、最後の角から先頭へも辺を張る。
- 横軸を列、縦軸を上向きに増える行番号とすると、辺をたどる左側が真のマス。外周は反時計回り、穴は時計回り。行が画面下向きに増える表示では見かけの回転方向が逆になる。
- 斜めの角だけで接触する箇所では、真を辺共有でつなぐ4近傍として進路を選ぶ。輪郭は辺を重複しないが、角を同じ輪郭が再訪する場合はある。出力順は未規定。

`occupied` は長方形の `vector<vector<bool>>`。行長が異なれば `invalid_argument`、格子の角の個数が `size_t` に収まらなければ `length_error`。真のマスがなければ空。
時間・領域は $O(HW)$。列幅 $0$ でも行の検査に $O(H)$。境界辺を1単位ずつ返すため、長く真っすぐな辺も途中の格子の角を含む。

## 適用例

「ビットマップの塗りつぶしから外周と穴の格子辺を復元する」。

## 使用例

~~~cpp
#include "daily/geometry/GridRegionBoundary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<bool>> a{ {true, false}, {false, true}};
    const auto borders = grid_region_boundary(a);
    assert(borders.size() == 2 && borders[0].size() == 4 && borders[1].size() == 4);
}
~~~
