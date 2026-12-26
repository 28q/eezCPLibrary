---
title: 道路全体の向きを一括反転しながら最少費用で移動する
documentation_of: ../../daily/algorithm/WholeNetworkDirectionFlips.hpp
---

## 問題

有向道路の順行に1、道路すべての向きの同時反転にXを払う。始点から終点へ到達する最少費用。

## API

`whole_network_direction_flips(n, edges, s, t, flip_cost)`。頂点番号は 0 始まり。反転料金は非負の `uint32_t`。最小費用を `optional<uint64_t>` で返す。

## 計算量

$N$ 頂点、$M$ 辺に対し時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

反転回数の偶奇だけで全道路の状態が決まる。都市と偶奇の直積で、同じ都市の層間を反転料金、層内を向きに従って 1 で結ぶと、元の旅程と費用を保った対応がある。全辺非負なので Dijkstra 法でよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WholeNetworkDirectionFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(whole_network_direction_flips(3,{{1,0},{1,2}},0,2,3)==8);
}
~~~
{% endraw %}
