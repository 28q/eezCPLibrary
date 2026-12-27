---
title: 長さの異なる項目を一様に選んで繰り返す時刻別再生確率
documentation_of: ../../daily/algorithm/PlaylistTimeOccupancy.hpp
---

正の整数長を持つ項目を、再生のたび独立一様に一つ選んで最後まで流す。指定時刻 $X+0.5$ に各番号が再生されている確率を求める。

## API

`eez::daily::playlist_time_occupancy(durations,x)`

各項目の確率を元の順番で法 998244353 として返す。同じ長さでも番号は区別する。 空リスト、非正の長さ、負の時刻は不可。項目数は法より小さい。

**計算量：** 相異なる長さを $D$ として $O(N\log N+XD+N+X)$ 時間、$O(N+X)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PlaylistTimeOccupancy.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=playlist_time_occupancy({1,1},8); assert(q[0]==499122177 && q[1]==499122177);
}
~~~

## 成立する理由

各整数時刻に新たな項目が始まる確率を、長さごとにまとめた遷移で求める。長さ $t$ の番号が再生中なのは開始が $X-t+1$ 以降のときで、開始確率の範囲和から各番号の確率が得られる。

**関連問題：** [ABC323E](https://atcoder.jp/contests/abc323/tasks/abc323_e)
