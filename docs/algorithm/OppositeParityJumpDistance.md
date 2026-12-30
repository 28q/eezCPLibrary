---
title: 位置別跳躍幅付きグラフで異なる値の偶奇の頂点までの最短路
documentation_of: ../../daily/algorithm/OppositeParityJumpDistance.hpp
---

## 問題

各地点iではi±a[i]へ進める。各始点について値の偶奇が逆の地点に初めて達する最少回数。

## API

`opposite_parity_jump_distance(a)`。非負の `uint32_t` 配列から開始位置ごとの最短手数を `vector<int>` で返す。範囲外に跳ぶことはできない。空列の結果は空。

## 計算量

$N$ 地点に対し時間・空間 $O(N)$。

## なぜ正しいか

法が偶数の地点をすべて終端にして辺を逆向きにたどる多始点 BFS は、偶数終端への最短距離を全頂点について求める。同じことを奇数で行い、自分と逆側の偶奇の結果だけを使う。各頂点の出辺は高々 2 本。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OppositeParityJumpDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((opposite_parity_jump_distance({1,2,1})==std::vector<int>{1,-1,1}));
}
~~~
{% endraw %}
