---
title: 全セルから境界への値非増加経路を保証する最小点加算
documentation_of: ../../daily/algorithm/TerrainEscapeFill.hpp
---

整数標高の盤面に対し、すべてのセルから境界へ高さ非増加の経路ができるように、セルを持ち上げる。各セルに必要な最小の高さと総増加量を求める。

## API

`terrain_escape_fill(z)`（名前空間 `eez::daily::board`）

`TerrainFill{level,volume}`。四近傍で排水し、盤端はそのまま出口。負の標高もよい。`volume` は単位面積での貯水量と同じ。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TerrainEscapeFill.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=terrain_escape_fill({{3,3,3},{3,-1,3},{3,3,3}});
    assert(p.level[1][1]==3 && p.volume==4);
}
~~~
{% endraw %}

## 判定の根拠

あるセルの出口水位は、そこから境界へ至る経路に含まれる元の標高の最大値を、経路全体で最小化した値である。境界から水位の小さい順に広げ、初めて到達した隣の水位を現在水位と隣の標高の大きい方にすれば、この最小値が確定する。親をたどれば非増加経路も実際に存在する。

## 計算量と契約

$N=HW\ge2$ で時間 $O(N\log N)$、空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
