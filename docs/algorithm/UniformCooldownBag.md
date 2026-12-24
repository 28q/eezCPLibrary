---
title: 同じラベルの間に一定の休止を置いて全件を消化する
documentation_of: ../../daily/algorithm/UniformCooldownBag.hpp
---

ラベルの多重集合から 1 単位時間あたり 1 件を選ぶか休む。同ラベルの 2 回の実行間には少なくとも $c$ 個の時間枠を挟む。 全件を実行するための最少時間を求める。

## API

名前空間は `eez::daily`。`minimum_cooldown_time(labels,cooldown)`。空なら 0。異なるラベル間には制約なし。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/UniformCooldownBag.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_cooldown_time(A{1,1,1,2,2,2},2)==8);
}
~~~

## 正当性と計算量

最大頻度を $f$、その頻度のラベル数を $m$ とする。最多ラベル各々の最後の実行を考えると $m$ 番目の最終出現は $(f-1)(c+1)+m$ より早くできない。総実行数 $N$ も下界。これらは達成可能：各ブロックで残数の大きい順に異なる $c+1$ 件までを選ぶ。残数の同率は固定のラベル順。続くブロックで同じラベルは前のブロックでの位置以前には前進しない（未選択で追いついた他ラベルが間に入ることはある）。短いブロックが必要なときは最後以外を休みで埋める。この構成では長さは両下界の最大。

要素数 $N$、色数 $D$ に対して時間 $O(N\log(D+1))$、追加空間 $O(D)$。
