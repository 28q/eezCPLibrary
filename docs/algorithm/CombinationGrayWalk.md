---
title: 固定個数の組合せのGray順列挙
documentation_of: ../../daily/algorithm/CombinationGrayWalk.hpp
---

$N$ 要素から $K$ 個を選ぶ全組合せを、連続する組合せが1要素の交換で移り合う順に列挙する。

## API

- `combination_gray_walk(n,k,visit)`：$0\le k\le n\le64$。コールバックは `CombinationGrayStep{mask,removed,added}` を受けます。
  `mask` は $0$ 始まりの要素番号に対応する `uint64_t` のビット集合です。
- 最初だけ `removed=added=n` で、有効な要素番号ではありません。以降は直前の組合せから外す要素・入れる要素が得られます。
  $K=0$ と $K=N$ も各 1 通りで、初回のコールバックだけを呼びます。
- コールバックが `false` を返すと直ちに打ち切る。最後の組合せで `false` を返した場合も関数の戻り値は `false`。打ち切ると関数は `false`、すべてのコールバックが続行を返した場合のみ `true` です。

## 計算量

全列挙に $O(\binom NK)$ 時間、追加領域は $O(N)$。途中で止めた場合、呼び出したコールバック数を $T$ とすると時間は $O(N+T)$。いずれもコールバック内の処理時間・保持領域は除きます。各遷移で差分だけを使って集計を更新できます。

~~~cpp
#include "daily/algorithm/CombinationGrayWalk.hpp"
#include <cassert>
int main() {
    int count=0;
    auto ok=eez::daily::combination_gray_walk(4,2,[&](auto step){
        assert(std::popcount(step.mask)==2);
        ++count;
        return true;
    });
    assert(ok && count==6);
}
~~~
