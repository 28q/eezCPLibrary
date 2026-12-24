---
title: 3杭ハノイの任意配置間の最少移動回数を求める
documentation_of: ../../daily/algorithm/HanoiConfigurationDistance.hpp
---

## 問題

円盤ごとの現在の杭と目標の杭が与えられる。3本の杭で小さい円盤の上へ大きい円盤を置かずに目標配置を作る最少回数を求める。

## API

`hanoi_configuration_distance(p,q)` は最少回数（指数長の手順は展開しない）を返す。

円盤は小さい順、杭は 0/1/2。最大の不一致円盤とそれより小さい円盤の合計が63枚以下。より大きくて既に一致する円盤の数にはこの上限はかからない。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(1)$。

## なぜ正しいか

最大の不一致円盤は、最短路では目標杭へ直接1回か、第三杭経由で2回だけ動く。各大円盤移動時には全ての小円盤が残り1本にまとまるため、両候補の距離を独立に足して比較できる。任意配置から単一杭への距離は大きい順に1回の走査で計算する。[D. Romik, Shortest Paths in the Tower of Hanoi Graph](https://epubs.siam.org/doi/10.1137/050628660)。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HanoiConfigurationDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0}, q{2,2,2};assert(hanoi_configuration_distance(p,q)==7);
}
~~~
{% endraw %}
