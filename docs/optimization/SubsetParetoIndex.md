---
title: 符号付き 0/1 ナップサック
documentation_of: ../../daily/optimization/SubsetParetoIndex.hpp
---

## 問題

重さと価値が符号付き整数の品物列と複数の容量に対して、容量以下になる部分集合の最大価値と選んだ品物を求める。

## API

- `SubsetParetoIndex(items, budget)`：`Item{weight, value}` の列を前処理します。
  両方とも符号付き64ビット。品物数の上限は64で、超過は `invalid_argument`。
  `budget` は途中も含む各半分の包絡の登録件数上限です。
  0および上限超過は `length_error`。
- `best(capacity)`：総重量が符号付き128ビットの `capacity` 以下の中で
  価値最大、同値なら数値として最小のマスクを返します。
  結果は `{used_weight, value, mask}`。前2つは符号付き128ビット（コンパイラの `__int128_t` が必要）で、
  マスクの第 i ビットは入力の第 i 品物（0始まり）です。
  空集合も候補ですが、容量が負なら選べません。解なしは `nullopt`。

半分ずつ、重さ順に並べた包絡を「品物を取る／取らない」の2列としてマージします。
より軽い状態が価値とマスクの優先順で劣らなければ、重い状態は後続の追加でも不要です。
前処理は途中の包絡サイズの総和に比例し、最悪 O(2^ceil(n/2))。
左右の最終サイズを L, R とすると問い合わせは O(L+R)、追加領域は O(1) です。
前処理中は片側の旧・新包絡と完成済みの反対側を持つため、
最大3個の包絡それぞれに `budget` 件相当までの領域を要求します。これは登録件数の上限であり、実メモリのバイト上限を保証するものではありません
（ベクトルの管理領域とアロケータのオーバーヘッドを除く）。

```cpp
#include <cassert>
#include "daily/optimization/SubsetParetoIndex.hpp"

int main() {
    using Index = eez::daily::SubsetParetoIndex;
    const Index::Item items[] = { {-5, -1}, {4, 8}, {4, 8} };
    const Index index(items, 16);
    const auto ans = index.best(-1);
    assert(ans && ans->used_weight == -1 && ans->value == 7 && ans->mask == 3);
}
```

[ABC032 D](https://atcoder.jp/contests/abc032/tasks/abc032_d) の小さい品物数のケースは特殊例です。
他のデータセットの制約を利用する解法は含みません。
