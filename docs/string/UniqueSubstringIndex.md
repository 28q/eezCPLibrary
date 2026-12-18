---
title: 区間を覆う最短の一意部分文字列
documentation_of: ../../daily/string/UniqueSubstringIndex.hpp
---

## 問題

固定列 $S$ に対して、本文中にただ一度だけ現れる連続部分列を求める。
指定位置から始まる最短のもの、または指定の非空区間を覆う最短のものを求められる。

## API

名前空間は `eez::daily`。

- `UniqueSubstringIndex(s)`：バイト列の `std::string_view` または整数列の `std::span` を前処理する。`size()` は列長。$N$ が `INT_MAX` 以上なら `std::length_error`。
- `shortest_length_at(i)`：位置 $i$ から始まる一意な部分列の最短長。正しい位置でも該当なしは `std::nullopt`。$i$ が $[0,N)$ の外なら `std::out_of_range`。
- `shortest_cover(l,r)`：非空区間 $[l,r)$ を覆う一意な最短区間の両端を返す。結果も 0-indexed 半開区間。同じ長さなら最左。列全体は必ず候補になるので、戻り値は optional ではない。空や範囲外の区間は `std::out_of_range`。

~~~cpp
#include "daily/string/UniqueSubstringIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::UniqueSubstringIndex index("ababa");
    assert(index.shortest_length_at(1) == 3);
    assert((index.shortest_cover(2, 3) == std::pair{1, 4}));
    assert(!index.shortest_length_at(4));
}
~~~

## 計算量

構築は時間 $O(N\log N)$。開始位置指定は $O(1)$、区間を覆う問い合わせは $O(\log N)$。
構築時の最大領域と構築後の領域は $O(N+(N/64)\log(N/64+1))$。

各接尾辞について、接尾辞配列で隣と一致する長さに 1 を足すと、最短の一意な接頭辞長になる。
一意になれる開始位置は列の先頭から連続し、その最短終了位置は単調非減少。
