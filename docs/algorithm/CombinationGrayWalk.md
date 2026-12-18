---
title: 固定個数の組合せのGray順列挙
documentation_of: ../../daily/algorithm/CombinationGrayWalk.hpp
---

$N$ 要素から $K$ 個を選ぶ全組合せを、連続する組合せが1要素の交換で移り合う順に列挙する。

## API

- `combination_gray_walk(n,k,visit)`：$0\le k\le n\le64$。コールバックは `mask,removed,added` を持つ構造体を受ける。
- 最初だけ `removed=added=n`。以降は直前の組合せから外す要素・入れる要素が得られる。
- コールバックが `false` を返すと直ちに打ち切る。関数の戻り値は完走したかどうか。

## 計算量

全列挙に $O(\binom NK)$ 時間、追加領域は $O(N)$。各遷移で差分だけを使って集計を更新できる。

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
