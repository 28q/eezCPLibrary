---
title: 二択方向の機能グラフ上の全始点分布の有限時刻遷移
documentation_of: ../../daily/algorithm/ArrowLinePopulation.hpp
---

## 問題

各地点の矢印に従い毎歩左右へ移動する。初期人数と手数から最終人数列と左右の範囲外へ出た人数を求める。

## API

`arrow_line_population(directions, population, k)`。`L/R` と初期人数列、`uint64_t` の手数に対して `{at,left_out,right_out}` を返す。一度範囲外に出た人は戻らない。人数の合計が表現できない出力成分は例外。

## 計算量

$N$ 地点に対し時間・空間 $O(N)$。手数 $K$ の大きさには依存しない。

## なぜ正しいか

同じ矢印が連続する区間内では一方向に直進する。境界に達すると、外側なら流出し、内側なら隣り合う R と L の二頂点を永久に往復する。連続区間の端までの距離を引き、残り手数の偶奇を調べるだけで各出発地点の行き先が決まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ArrowLinePopulation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=arrow_line_population("RLLR",{2,3,4,5},2);
    assert((r.at==std::vector<std::uint64_t>{6,3,0,0}) && r.right_out==5);
}
~~~
{% endraw %}
