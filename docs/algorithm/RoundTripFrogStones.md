---
title: 中継石を2度使わず往復するときの最大跳躍を最小化する
documentation_of: ../../daily/algorithm/RoundTripFrogStones.hpp
---

## 問題

順に並んだ石の座標が与えられる。左端から右端へ行き左端へ戻る過程で各中継石は高々1度だけ使えるとき、必要な最大跳躍距離を最小にする。

## API

`round_trip_frog_stones(x)` は最小の最大跳躍距離・往復の石番号列を返す。

x は空でない狭義昇順の int32_t 列。石が1つなら0。最適経路は全ての石を高々1回（左端だけ往復）使う。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

3つ連続する石を考える。中央の石は往路・復路の片方にしか使えず、他方は外側の石の間隔以上を一度に跳ぶ必要がある。中継石を1つおきに往路・復路へ分配すると、全区間でこの下界の最大値以下の跳躍だけで足りる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoundTripFrogStones.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> x{0,2,5,6,7};
    auto s=round_trip_frog_stones(x);assert(s.max_jump==5);
}
~~~
{% endraw %}
