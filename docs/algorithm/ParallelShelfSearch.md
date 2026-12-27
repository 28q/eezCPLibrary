---
title: 検索速度の違う担当者の棚に品を配り、需要重み付きの検索時間を最小化する
documentation_of: ../../daily/algorithm/ParallelShelfSearch.hpp
---

各品を一人の棚の一箇所に置く。担当者 $j$ の棚の先頭から $k$ 番目の品を見つけるまでの時間は $k s_j$。品ごとに検索の重みがある。 重み付き検索時間の合計が最少となる、各棚の先頭からの品の元添字列を返す。

## API

`parallel_shelf_search(weights,speeds)`。速度係数は正、品がある場合は棚も必要。件数はそれぞれ100万まで。目的値を掛け合わせず正確な割当を生成する。

~~~cpp
#include "daily/algorithm/ParallelShelfSearch.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> w{9,2,1},s{1,3}; auto a=parallel_shelf_search(w,s); assert((a[0]==std::vector<std::size_t>{0,1,2}));
}
~~~

## 正当性と計算量

全棚の利用時間枠は各係数の正倍数列を合流させたもの。最初の $N$ 枠なら各棚に空きが生じない。二つの重みの交換により、大きな重みを早い枠へ移すと目的値は増えない。各棚の次の時間をヒープで管理する。

品数 $N$、棚数 $M$ に対して時間 $O(N\log(N+1)+(N+M)\log(M+1))$、空間 $O(N+M)$。
