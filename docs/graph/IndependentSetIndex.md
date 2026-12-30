---
title: 最大重み独立集合（必須・禁止頂点制約）
documentation_of: ../../daily/graph/IndependentSetIndex.hpp
---

小さい無向グラフで、使用を許す頂点と必ず使用する頂点を指定して、
重みの合計が最大になる独立集合を求めます。グラフと重みを固定した複数の照会に使えます。

## API

`eez::daily::IndependentSetIndex(weights, edges, max_table_entries)` を構築します。
`weights` は頂点順の64ビット符号付き整数列、`edges` は0-index の無向端点対です。
0頂点から46頂点までを扱います。並行辺は1本と同じで、自己ループを持つ頂点は選べません。

- `full_mask()`：全頂点の `uint64_t` マスク。第 i ビットが頂点 i です。
- `best(allowed, required=0)`：最大重み `score`（`__int128_t`）と選択頂点マスク `vertices`。
  同じ最大重みなら、数値として最小のマスクを返します。
  必須頂点が許可マスク外・自己ループ付き・互いに隣接のいずれかなら `std::nullopt`。
  両マスクとも頂点集合の範囲外に 1 がある場合は、制約の両立を調べる前に例外。
- 構築時の `max_table_entries` は右半分の前処理表の上限で、既定は $2^{23}$ 項目。頂点数と表の上限を先に検査し、辺端点を検査してから表を確保する。
  空グラフでも表を 1 項目作る。上限や頂点数制限を超える場合は `std::length_error`、範囲外の端点やビットは `std::out_of_range` です。

```cpp
#include "daily/graph/IndependentSetIndex.hpp"
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

int main() {
    const std::vector<std::int64_t> w{4, 7, -2, 4};
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {1, 3} };
    const eez::daily::IndependentSetIndex index(w, edges);
    const auto a = index.best(index.full_mask());
    assert(a && a->score == 8 && a->vertices == 9); // 頂点 0, 3
    const auto b = index.best(index.full_mask(), 4);
    assert(b && b->score == 6 && b->vertices == 13); // さらに頂点 2
    assert(!index.best(index.full_mask(), 3)); // 0 と 1 は隣接
}
```

## 計算量

頂点を左 L 個と右 R 個（R は n の半分を切り捨て）に分けます。
右側の全ての許可部分集合について、1頂点を含める場合と含めない場合を比較して表を作ります。
照会では必須頂点とその隣接頂点を処理し、左側の残りを選ぶごとに右側の表を使います。
必須頂点は重みが負でも採用する。必須がなければ空集合も候補で、全ての重みが非正なら空集合になる。
重みが非正の非必須頂点は、削除しても重みが減らずマスクが小さくなるので探索から除けます。

前処理時間は O(n+m+2^R)、保存メモリは O(n+2^R) です。
右側の二つの配列の要素は1項目あたり16バイトと4バイトで、46頂点では表だけで160 MiB。左側の候補数が多いと各照会も指数時間で、46頂点なら高速という保証はない。
1照会の時間は、左側に残る選択候補数 f に対し O(n+2^f) です。
GCC / Clang の128ビット整数拡張を使います。

検証：[Maximum Independent Set](https://judge.yosupo.jp/problem/maximum_independent_set)（単位重み・全頂点許可）。
重みと必須条件は、独立した部分集合全探索で検証します。
