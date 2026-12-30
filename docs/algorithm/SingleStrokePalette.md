---
title: 各正の値を高々1回使う区間一括代入による列構成
documentation_of: ../../daily/algorithm/SingleStrokePalette.hpp
---

背景色 0 の列に各正の色を高々一度ずつ区間塗りし、指定された配色を作る。 一色一手の塗装順と区間。

## API

`eez::daily::single_stroke_palette(q)`

色は 0 以上。0 は塗料ではなく、最後まで未塗装の背景。負の色または不可能な配色は `std::nullopt`。

**計算量：** 異なる色数 $C$ として $O(N\log(C+1))$ 時間、$O(C)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SingleStrokePalette.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> q{1,2,2,1,0,3};
    assert(single_stroke_palette(q)->size()==3);
    assert(!single_stroke_palette(std::vector<int>{1,2,1,2}));
}
~~~

## 成立する理由

ある色の最初と最後の出現の間は、その色の一筆に含まれる。塗る範囲をこの区間に縮めても最終色は変わらない。重なる色区間は入れ子になり、ある点では現在開いている一番内側の色だけが見える必要がある。初出で積み、最終出現で外す走査でこの条件を検査する。初出順に各最小区間を塗れば十分。
