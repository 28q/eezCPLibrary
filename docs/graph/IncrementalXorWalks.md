---
title: 辺追加に対応する XOR 歩道空間 (IncrementalXorWalks)
documentation_of: ../../daily/graph/IncrementalXorWalks.hpp
---

無向グラフに XOR ラベル付きの辺を順に追加する。二頂点を結ぶ歩道で辺ラベルの XOR として取り得る値を求める。頂点や辺を繰り返し通ってよい。

## 問題例

辺を追加した時点ごとに、指定した二頂点間の歩道で作れる XOR の最小値・最大値や、異なる値の順位を求める。閉路を回って余分な XOR を加えられる。

## API

- `IncrementalXorWalks<Word>(n)`: 辺のない無向グラフから開始する。`Word` はcv 修飾のない符号なし整数型（`bool` を除く）。負の頂点数は `std::invalid_argument`。
- `insert(u,v,label)`: 辺を追加する。自己ループと多重辺を許し、同じ頂点間でも異なるラベルの辺を追加できる。
- `query(u,v)`: 非連結なら `nullopt`。連結なら `offset XOR span(pivots)` を表す所有型のスナップショットを返し、後続の挿入や構造の破棄の影響を受けない。公開の `pivots` は最上位の 1 ビットが厳密に降順の階段形なので、この条件を壊す変更をすると検索は保証されない。`minimum()`、`maximum()`、`contains(x)`、`rank()`、異なる値の 0 始まりの `kth(k)` を利用できる。
- 同じ頂点への空歩道の XOR は 0。挿入・照会で範囲外の頂点を指定すると `std::out_of_range`。単純パスのみに限定する問題には使えない。

## 計算量

追加 $O(B^2+\log(N+1))$、空間取得 $O(B+\log(N+1))$、空間内の検索 $O(B)$。スナップショットごとに $O(r)$ 領域（$r$ はそのランク）。構造本体の領域 $O(N+R)$。ランク $0$ のスナップショット領域は定数。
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
