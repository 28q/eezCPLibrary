---
title: 重複を含む順列の個数・順位・選択
documentation_of: ../../daily/algorithm/MultisetPermutation.hpp
---

## 問題

重複を含む値の多重集合に対して、区別できる順列の個数を求める。
さらに、辞書順で $k$ 番目の順列、または指定した順列の順位を求める。

## API

名前空間は `eez::daily`。

- `MultisetPermutation(pool, less={})`：多重集合を登録する。辞書順は狭義弱順序の `less` で決まります。等値はどちらも比較で先に来ないとき。同値な要素同士の交換は別の順列として数えません。復元では同値類に属するすべての位置に、その類の代表値を返します（出現数は変わりません）。
- `count(cap)`：個数と `cap` の小さい方を `value` に返す。厳密に `cap` を上回る場合だけ `exceeds` が真。
- `kth(k)`：0 始まりで $k$ 番目の順列。該当なしは `nullopt`。$k$ は `uint64_t` の最大値も指定できる。
- `rank(seq, cap)`：0 始まりの順位を `count` と同じ規則で返す。多重集合が異なる列には `nullopt`。上限を超えた後は候補の個数計算を止めますが、残りの要素が元の多重集合に一致するかは検査します。
- `cap` の既定値は `uint64_t` の最大値。空の多重集合には空列が 1 通りだけあります。`exceeds=false` なら `value=cap` でも厳密値が得られています。

~~~cpp
#include "daily/algorithm/MultisetPermutation.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::MultisetPermutation p(std::vector{1, 1, 2});
    assert(p.count().value == 3);
    assert((p.kth(1) == std::vector{1, 2, 1}));
    auto rank = p.rank(std::vector{2, 1, 1}, 1);
    assert(rank && rank->value == 1 && rank->exceeds);
}
~~~

## 計算量

長さを $N$、異なる値の個数を $\sigma$ とする。
構築 $O(N\log N)$。個数は二項係数の積を上限で打ち切り、最悪 $O(N\log N)$。
順位・選択は、各位置で最大 $\sigma$ 個の候補を調べ、最悪 $O(N^2\sigma\log N)$。
順位・選択に必要な作業領域は出力を除き $O(\sigma)$。大きい列で多数の照会を行うための索引ではない。
