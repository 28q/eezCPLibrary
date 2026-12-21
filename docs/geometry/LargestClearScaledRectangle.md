---
title: 矩形障害物を避ける固定縦横比の最大配置
documentation_of: ../../daily/geometry/LargestClearScaledRectangle.hpp
---

## 問題

軸平行な枠と閉矩形の障害物、正の整数の幅・高さ比 $u:v$ に対して、幅 $ku$、高さ $kv$ の矩形を枠内の整数座標に置く。
置く矩形の内部が全障害物と交わらない最大の非負整数 $k$ を求める。境界での接触は許す。

## API

- `eez::daily::largest_clear_scaled_rectangle(box,obstacles,unit_width=1,unit_height=1)`：`ClearRectangleBox{low,high}` の枠と障害物を渡す。返値は最大の `scale` と達成する `rectangle`。正の大きさが置けなければ、大きさ0の枠の左下隅を返す。
- `place_clear_rectangle(box,obstacles,width,height)`：指定した正の整数の幅・高さで配置例を返す。置けなければ `nullopt`。
- 閉じた障害物は重なってもよく、枠の外にあってもよい。幅0・高さ0の障害物は点・線分として扱う。
- 各座標は $[-10^9,10^9]$。幅や高さの引数が0、上下限の逆転、範囲外の座標は `invalid_argument`。

~~~cpp
#include "daily/geometry/LargestClearScaledRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const ClearRectangleBox obstacles[]{ { {2,2},{2,2} } };
    const auto r=largest_clear_scaled_rectangle({ {0,0},{4,4} },obstacles);
    assert(r.scale==2);
}
~~~

## 計算量

幅・高さを固定すると、各障害物によって置けなくなる左下隅の位置は軸平行矩形になる。
禁止される左下隅の領域を走査し、被覆されない整数点があるか判定する。最大倍率は判定結果を二分探索する。

障害物数 $N\ge2$、倍率の上限 $C$ に対し、1回の配置判定は時間 $O(N\log N)$、領域 $O(N)$。

障害物数 $1$ 以下の判定・領域は定数。最大倍率の探索では配置判定を $O(\log C)$ 回行う（$C\le1$ なら定数回）。
最大倍率を求める時間は $O(N\log N\log C)$。$C\le1$ なら配置判定1回と同じ上界。
