---
title: 辺追加に対応する XOR 歩道空間 (IncrementalXorWalks)
documentation_of: ../../daily/graph/IncrementalXorWalks.hpp
---

無向グラフに XOR ラベル付きの辺を順に追加する。二頂点を結ぶ歩道で辺ラベルの XOR として取り得る値を求める。頂点や辺を繰り返し通ってよい。

## 問題例

辺を追加した時点ごとに、指定した二頂点間の歩道で作れる XOR の最小値・最大値や、異なる値の順位を求める。閉路を回って余分な XOR を加えられる。

## API

- `IncrementalXorWalks<Word>(n)`: 辺のない無向グラフから開始する。`Word` は符号なし整数型。
- `insert(u,v,label)`: 辺を追加する。自己ループと多重辺を許し、同じ頂点間でも異なるラベルの辺を追加できる。
- `query(u,v)`: 非連結なら `nullopt`。連結なら `offset XOR span(pivots)` を表すスナップショットを返す。`minimum()`、`maximum()`、`contains(x)`、`rank()`、異なる値の 0 始まりの `kth(k)` を利用できる。
- 空歩道の XOR は 0。単純パスのみに限定する問題には使えない。

## 計算量

追加 $O(B^2+\log N)$、空間取得 $O(B+\log N)$、空間内の検索 $O(B)$、領域 $O(N+R)$。
$N$ は頂点数、$B$ は整数型のビット幅、$R$ は現在の全成分の XOR 基底のランクの総和（構造本体のみ）。 C++20、AVX2 不要です。

連結成分ごとに代表点への XOR ポテンシャルを持つ。既に連結な頂点を結ぶ辺を加えると、木上の経路との XOR の差が新たな閉路基底の候補になる。

```cpp
#include "daily/graph/IncrementalXorWalks.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        IncrementalXorWalks<unsigned> x(3);
        x.insert(0,1,4);
        x.insert(1,2,3);
        assert(x.query(0,2)->minimum()==7);
        x.insert(0,2,2);
        const auto s = x.query(0,2);
        assert(s->minimum()==2 && s->maximum()==7 && s->kth(1)==7);
}
```
