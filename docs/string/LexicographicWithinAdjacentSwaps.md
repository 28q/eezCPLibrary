---
title: 隣接交換回数を制限した辞書順最小化
documentation_of: ../../daily/string/LexicographicWithinAdjacentSwaps.hpp
---

## 問題

列 $A$ と非負整数 $K$ に対して、隣接する2要素の交換を高々 $K$ 回行って得られる辞書順最小の列を求める。
選んだ列に対応する元の添字順と交換回数も求める。

## API

- `eez::daily::lexicographic_within_adjacent_swaps(a,k,cmp=std::less<>{})`：`size()` と添字アクセスを持つ列と `uint64_t` の予算を渡す。比較器は厳密弱順序を定める。比較器を変えるとその順序で最小化する。
- `indices` は値を取り出す順の元の0始まりの添字。比較器で同値な要素の相対順は維持する。
- `swaps_used` は返した添字順を実現する最小の交換回数。交換操作そのものは列挙しない。空入力なら費用0と空の添字列。予算0なら元の添字順を返す。

~~~cpp
#include "daily/string/LexicographicWithinAdjacentSwaps.hpp"
#include <cassert>
#include <string_view>
int main() {
    const auto v = eez::daily::lexicographic_within_adjacent_swaps(std::string_view("4321"), 4);
    assert((v.indices == std::vector<std::size_t>{3,1,0,2}));
    assert(v.swaps_used == 4);
}
~~~

## 計算量

予算が $k$ 残るとき、残存列の先頭 $k+1$ 個（足りなければ全部）から次の要素を選べる。
セグメント木で残存数と最小要素を持ち、辞書順が最小の要素を選んで先頭に移す費用を引く。

長さ $N$ に対して時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ の場合は定数時間。

## 検証問題

- [LeetCode 1505: Minimum Possible Integer After at Most K Adjacent Swaps On Digits](https://leetcode.com/problems/minimum-possible-integer-after-at-most-k-adjacent-swaps-on-digits/)
